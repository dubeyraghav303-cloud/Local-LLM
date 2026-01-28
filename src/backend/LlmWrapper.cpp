#include "LlmWrapper.h"
#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>
#include <sstream>

const llama_vocab* get_vocab(llama_model* model) {
    return llama_model_get_vocab(model);
}

LlmWrapper::LlmWrapper() {}

LlmWrapper::~LlmWrapper() {
    if (ctx) llama_free(ctx);
    if (model) llama_free_model(model);
    llama_backend_free();
}

bool LlmWrapper::loadModel(const LlmConfig& config) {
    llama_backend_init();

    llama_model_params model_params = llama_model_default_params();
    model_params.n_gpu_layers = config.n_gpu_layers;

    model = llama_load_model_from_file(config.modelPath.c_str(), model_params);
    if (!model) {
        std::cerr << "Failed to load model: " << config.modelPath << std::endl;
        return false;
    }
    return true;
}

std::string LlmWrapper::applyChatTemplate(const std::string& userText) {
    std::stringstream ss;
    ss << "<|im_start|>system\n"
       << "You are CodeWriter, an expert AI software engineer. "
       << "You write concise, high-performance code. "
       << "<|im_end|>\n"
       << "<|im_start|>user\n" 
       << userText 
       << "<|im_end|>\n"
       << "<|im_start|>assistant\n";
    return ss.str();
}

void LlmWrapper::generate(const std::string& prompt, std::function<void(const std::string&)> onTokenCallback) {
    stopGeneration = false;

    // 1. Reset Context (Goldfish Memory)
    if (ctx) {
        llama_free(ctx);
        ctx = nullptr;
    }

    llama_context_params ctx_params = llama_context_default_params();
    ctx_params.n_ctx = 4096;          // Context Window
    ctx_params.n_batch = 4096;        // <--- FIX 1: Increase Processing Capacity
    ctx_params.n_threads = 6;
    ctx_params.n_threads_batch = 6;
    
    ctx = llama_new_context_with_model(model, ctx_params);
    if (!ctx) {
        std::cerr << "Failed to reset context!" << std::endl;
        return;
    }
    std::cout << "🔄 CONTEXT RESET: Memory is fresh." << std::endl;

    std::string formattedPrompt = applyChatTemplate(prompt);
    const llama_vocab* vocab = get_vocab(model);
    
    // 2. Tokenize
    int n_prompt_tokens = -llama_tokenize(vocab, formattedPrompt.c_str(), formattedPrompt.length(), NULL, 0, true, true);
    std::vector<llama_token> tokens_list(n_prompt_tokens);
    
    if (llama_tokenize(vocab, formattedPrompt.c_str(), formattedPrompt.length(), tokens_list.data(), tokens_list.size(), true, true) < 0) {
        std::cerr << "Tokenization failed" << std::endl;
        return;
    }

    // 3. Prepare Batch
    // <--- FIX 2: Initialize Batch with larger size
    llama_batch batch = llama_batch_init(4096, 0, 1); 

    batch.n_tokens = 0;
    for (size_t i = 0; i < tokens_list.size(); i++) {
        batch.token[batch.n_tokens] = tokens_list[i];
        batch.pos[batch.n_tokens] = i;
        batch.n_seq_id[batch.n_tokens] = 1;
        batch.seq_id[batch.n_tokens][0] = 0;
        batch.logits[batch.n_tokens] = false;
        batch.n_tokens++;
    }
    batch.logits[batch.n_tokens - 1] = true;

    // 4. Decode (This is where it crashed before)
    if (llama_decode(ctx, batch) != 0) {
        std::cerr << "llama_decode failed!" << std::endl;
        llama_batch_free(batch);
        return;
    }

    int n_cur = batch.n_tokens;
    llama_sampler* smpl = llama_sampler_init_greedy();

    // 5. Generation Loop
    while (n_cur < llama_n_ctx(ctx) && !stopGeneration) {
        llama_token new_token_id = llama_sampler_sample(smpl, ctx, batch.n_tokens - 1);

        if (llama_token_is_eog(vocab, new_token_id)) {
            break;
        }

        char buf[256];
        int n = llama_token_to_piece(vocab, new_token_id, buf, sizeof(buf), 0, true);
        
        if (n > 0) {
            std::string piece(buf, n);
            onTokenCallback(piece);
        }

        batch.n_tokens = 0;
        batch.token[0] = new_token_id;
        batch.pos[0] = n_cur;
        batch.n_seq_id[0] = 1;
        batch.seq_id[0][0] = 0;
        batch.logits[0] = true;
        batch.n_tokens = 1;

        n_cur++;

        if (llama_decode(ctx, batch) != 0) {
            std::cerr << "Decode failed inside loop" << std::endl;
            break;
        }
    }
    
    llama_sampler_free(smpl);
    llama_batch_free(batch);
}

void LlmWrapper::stop() {
    stopGeneration = true;
}