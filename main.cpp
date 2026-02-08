#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>

using namespace std;

// VARIABLE RESILIENCE: Memori internal mandiri
map<string, string> memory;

// THE MEGA DICTIONARY (Tumpah-tumpah bau komputer)
map<string, string> brain;

void loadDictionary() {
    // --- [1] OUTPUT & EXFILTRATION ---
    vector<string> out = {"say", "reveal", "spit", "flex", "broadcast", "echo", "notify", "emit", "leak", "deploy", "dump", "transmit", "present", "report", "voice", "export", "output", "manifest", "show", "announce", "visual", "publish", "upload", "sync-out", "logging", "return-data", "terminal-output", "stream-out", "trace-log", "print-stream"};
    for (auto& v : out) brain[v] = "out";

    // --- [2] STORAGE & MEMORY ---
    vector<string> store = {"stash", "hold", "keep", "preserve", "remember", "cache", "save", "lock", "archive", "bury", "hide", "secure", "dock", "inject", "overwrite", "allocate", "buffer", "initialize", "establish", "set", "assign", "define", "store", "register", "capture", "map", "seed", "fragment", "compile", "compress", "encrypt", "obfuscate", "salt", "hash", "serialize", "instantiate", "append", "merge", "join-bits", "slice-data", "format-data", "push", "pop", "enqueue", "dequeue", "vectorize", "normalize", "optimize"};
    for (auto& v : store) brain[v] = "store";

    // --- [3] DATA REFINERY (New!) ---
    vector<string> refine = {"parse", "sanitize", "obfuscate", "decode", "encode", "decrypt", "encrypt", "compress", "decompress", "minify", "beautify", "serialize", "deserialize", "flatten", "unfold", "map", "reduce", "filter", "sort", "reverse", "shuffle", "slice", "splice", "truncate", "pad", "normalize", "validate", "verify", "authenticate", "reconcile", "patch", "diff", "merge", "synchronize", "calibrate", "transform", "transpile"};
    for (auto& v : refine) brain[v] = "refine";

    // --- [4] FLOW & CONCURRENCY (New!) ---
    vector<string> flow = {"await", "defer", "resume", "suspend", "yield", "interrupt", "signal", "broadcast", "multicast", "propagate", "throttle", "debounce", "schedule", "dispatch", "enqueue", "dequeue", "pipeline", "cascade", "trigger", "fire", "branch", "loop", "iterate", "recurse", "retry", "fallback", "abort", "cancel", "spawn", "fork"};
    for (auto& v : flow) brain[v] = "flow";

    // --- [5] HARDWARE & KERNEL (New!) ---
    vector<string> hardware = {"mount", "unmount", "eject", "partition", "format", "burn", "flash", "provision", "allocate", "deallocate", "free", "lock", "unlock", "claim", "release", "benchmark", "overclock", "throttle", "cool", "spin-up", "spin-down", "poll", "watch", "monitor", "reboot", "shutdown", "halt", "bootstrap"};
    for (auto& v : hardware) brain[v] = "hardware";

    // --- [6] AI & COGNITIVE (New!) ---
    vector<string> ai = {"train", "predict", "infer", "classify", "cluster", "recognize", "detect", "learn", "adapt", "optimize", "simulate", "evolve", "synthesize", "generate", "tokenize", "embed", "vectorize", "backpropagate", "convolve"};
    for (auto& v : ai) brain[v] = "ai";

    // --- [7] NETWORK & HACKING ---
    vector<string> fetch = {"get", "grab", "yoink", "fetch", "request", "intercept", "pull", "capture", "steal", "sniff", "clone", "hook", "ping", "trace", "sync", "tunnel", "scrape", "crawl", "mirror", "forward", "redirect", "bypass", "spoof", "flood", "handshake", "connect", "link-up", "socket-open", "listener-start", "recon", "breach"};
    for (auto& v : fetch) brain[v] = "fetch";
}

string clean(string text) {
    vector<string> fillers = {"please", "maybe", "hey", "computer", "now", "just", "bro", "actually", "try", "to", "like"};
    for (char &c : text) { if (c == '[' || c == ']' || c == ',' || c == '\"') c = ' '; }
    stringstream ss(text);
    string word, result = "";
    while (ss >> word) {
        string low = word; transform(low.begin(), low.end(), low.begin(), ::tolower);
        bool isTrash = false;
        for (string t : fillers) { if (low == t) { isTrash = true; break; } }
        if (!isTrash) result += low + " ";
    }
    return result;
}

void execute(string sentence) {
    sentence = clean(sentence);
    stringstream ss(sentence);
    vector<string> tokens;
    string t;
    while (ss >> t) tokens.push_back(t);
    if (tokens.empty()) return;

    string verb = tokens[0];
    if (brain.count(verb)) {
        string action = brain[verb];
        
        if (action == "out") {
            if (memory.count(tokens[1])) cout << ">> [DATA_EXFIL]: " << memory[tokens[1]] << endl;
            else { for(size_t i=1; i<tokens.size(); ++i) cout << tokens[i] << " "; cout << endl; }
        } 
        else if (action == "store" || action == "refine") {
            if (tokens.size() >= 3) {
                memory[tokens.back()] = tokens[1];
                cout << "[" << action << "]: Allocated " << tokens.back() << " with " << tokens[1] << endl;
            }
        } 
        else if (action == "fetch") {
            cout << "[SOCKET]: " << verb << " on " << tokens[1] << endl;
            memory[tokens.back()] = "PAYLOAD_FROM_" + tokens[1];
        } 
        else if (action == "flow" || action == "sys" || action == "hardware") {
            cout << "[PROCESS]: Invoking " << action << " op (" << verb << ") on " << tokens[1] << endl;
        }
        else if (action == "ai") {
            cout << "[NEURAL]: Running " << verb << " algorithm..." << endl;
            if (tokens.size() >= 3) memory[tokens.back()] = "AI_MODEL_RESULT";
        }
    } else {
        cout << "[WARN]: Unknown Keyword '" << verb << "'" << endl;
    }
}

int main() {
    loadDictionary();
    cout << "--- LanguageScript INDEPENDENT ENGINE v4.0 ---" << endl;
    cout << "Status: " << brain.size() << " Cyber Verbs Loaded." << endl;
    
    while(true) {
        string input;
        cout << "> ";
        getline(cin, input);
        if (input == "exit") break;

        string delimiter = "and then";
        size_t pos = 0;
        while ((pos = input.find(delimiter)) != string::npos) {
            execute(input.substr(0, pos));
            input.erase(0, pos + delimiter.length());
        }
        execute(input);
    }
    return 0;
}
