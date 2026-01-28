README.md
```markdown
# CodeWriter: The Local AI Engineer

**CodeWriter** is a native, high-performance AI IDE designed for macOS (Apple Silicon). It runs state-of-the-art Coding LLMs locally using Metal GPU acceleration, ensuring 100% privacy and zero latency.

Unlike cloud-based tools (Copilot/ChatGPT), CodeWriter works completely offline, processes your files securely on your device, and incurs no subscription costs.

## 🚀 Key Features

* **⚡️ Metal GPU Acceleration:** Optimized for Apple Silicon (M1/M2/M3) using `llama.cpp`.
* **🧠 "Goldfish Memory":** Intelligent context management that resets automatically to prevent crashes.
* **📎 Context-Aware:** Drag-and-drop file analysis (reads C++, Python, etc.).
* **🎨 Syntax Highlighting:** VS Code-style coloring for generated code blocks.
* **🛡️ Privacy First:** No data ever leaves your laptop.

---

## 🛠️ Prerequisites

Before building, ensure you have the following installed on your Mac:

1.  **Xcode Command Line Tools** (for C++ compilers):
    ```bash
    xcode-select --install
    ```
2.  **Homebrew** (Package Manager):
    ```bash
    /bin/bash -c "$(curl -fsSL [https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh](https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh))"
    ```
3.  **CMake & Qt6** (Build System & GUI Framework):
    ```bash
    brew install cmake qt
    ```

---

## 📥 Installation

### 1. Clone the Repository
```bash
git clone [https://github.com/yourusername/CodeWriter.git](https://github.com/yourusername/CodeWriter.git)
cd CodeWriter

```

### 2. Download the AI Model

**Important:** The AI model files are too large for GitHub. You must download the model manually.

1. Create a `models` directory in the project root:
```bash
mkdir models

```


2. Download the **Qwen 2.5 Coder 7B (Instruct)** model in GGUF format.
* **Filename:** `qwen2.5-coder-7b-instruct-q4_k_m.gguf`
* **Download Link:** [HuggingFace - Qwen2.5-Coder-7B-Instruct-GGUF](https://www.google.com/search?q=https://huggingface.co/Qwen/Qwen2.5-Coder-7B-Instruct-GGUF/resolve/main/qwen2.5-coder-7b-instruct-q4_k_m.gguf%3Fdownload%3Dtrue)


3. Move the downloaded file into the `models/` folder you just created.

**File Structure Check:**

```text
CodeWriter/
├── CMakeLists.txt
├── src/
├── vendor/
└── models/
    └── qwen2.5-coder-7b-instruct-q4_k_m.gguf  <-- MUST BE HERE

```

---

## 🏗️ Build Instructions

We use `CMake` to configure and build the application.

1. **Create a build directory:**
```bash
mkdir build
cd build

```


2. **Configure the project:**
```bash
cmake ..

```


*Note: If CMake complains about not finding Qt, try:* `cmake -DCMAKE_PREFIX_PATH=$(brew --prefix qt) ..`
3. **Compile:**
```bash
make

```


*This may take a few minutes. Wait for `[100%] Built target CodeWriter`.*

---

## ▶️ How to Run

Because this is a macOS App Bundle, the executable is tucked inside the `.app` package.

**To run it from the Terminal (Recommended for seeing logs):**

```bash
./CodeWriter.app/Contents/MacOS/CodeWriter

```

**To run it via GUI:**
You can also open the `build` folder in Finder and double-click `CodeWriter.app`.

---

## 🧩 Usage Guide

1. **Ask Questions:** Type normally in the chat input (e.g., *"Write a Python script to sort a list"*).
2. **Upload Context:** Click the **Paperclip (📎)** icon to select a code file. The AI will read it and answer questions about it.
3. **Syntax Highlighting:** Generated code will automatically appear with syntax coloring.

---

## 🔧 Troubleshooting

**Crash: "GGML_ASSERT failed / Batch Size Error"**

* **Cause:** You uploaded a huge file that exceeded the AI's "mouth" size.
* **Fix:** The app is configured for a context of 4096 tokens. Try uploading smaller chunks of code or restart the app to clear memory.

**Build Error: "Qt6 not found"**

* **Fix:** Ensure you ran `brew install qt` and try running:
```bash
export CMAKE_PREFIX_PATH="/opt/homebrew/opt/qt"
cmake ..

```



---

## 📜 License

MIT License. Built with `llama.cpp` and `Qt`.

```

```
