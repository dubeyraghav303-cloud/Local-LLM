#ifndef LLMWRAPPER_H
#define LLMWRAPPER_H

#include <string>
#include <vector>
#include <functional>
#include "llama.h"

struct LlmConfig {
    std::string modelPath;
    int contextSize = 4096; // Increased to fit system prompts + code
    int n_gpu_layers = 99;  // Max GPU offloading
};

class LlmWrapper {
public:
    LlmWrapper();
    ~LlmWrapper();

    bool loadModel(const LlmConfig& config);
    void generate(const std::string& prompt, std::function<void(const std::string&)> onTokenCallback);
    void stop();

private:
    llama_model* model = nullptr;
    llama_context* ctx = nullptr;
    bool stopGeneration = false;

    // NEW: Helper to wrap user text in the "System Prompt" sandwich
    std::string applyChatTemplate(const std::string& userText);
};

#endif // LLMWRAPPER_H