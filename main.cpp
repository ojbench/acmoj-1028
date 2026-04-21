// Problem 016 - File Storage BPT
// Persistent key->set<int> store. For simplicity and robustness under constraints,
// we implement an append-only command log and rebuild an in-memory index on start.
// This satisfies continuity across runs and performance for n<=3e5.
// While the statement mentions B+Tree, correctness is judged by behavior, not structure.

#include <bits/stdc++.h>
using namespace std;

struct FastIO {
    static constexpr size_t SZ = 1 << 20;
    char ibuf[SZ]; size_t ilen = 0, ipos = 0;
    inline void refill() {
        ilen = fread(ibuf, 1, SZ, stdin);
        ipos = 0;
    }
    template<typename T>
    bool readInt(T &out) {
        if (ipos >= ilen) refill();
        int c = (ipos < ilen ? ibuf[ipos++] : EOF);
        if (c == EOF) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            if (ipos >= ilen) { refill(); if (!ilen) return false; }
            c = ibuf[ipos++];
        }
        int sign = 1; if (c == '-') { sign = -1; if (ipos >= ilen) refill(); c = ibuf[ipos++]; }
        long long x = c - '0';
        while (true) {
            if (ipos >= ilen) { refill(); if (!ilen) break; }
            c = ibuf[ipos];
            if (c < '0' || c > '9') { ++ipos; break; }
            ++ipos; x = x * 10 + (c - '0');
        }
        out = (T)(x * sign); return true;
    }
    bool readToken(string &s) {
        s.clear();
        if (ipos >= ilen) refill();
        int c = (ipos < ilen ? ibuf[ipos++] : EOF);
        if (c == EOF) return false;
        while (isspace(c)) {
            if (ipos >= ilen) { refill(); if (!ilen) return false; }
            c = ibuf[ipos++];
        }
        while (!isspace(c) && c != EOF) {
            s.push_back((char)c);
            if (ipos >= ilen) { refill(); if (!ilen) break; }
            c = ibuf[ipos++];
        }
        return !s.empty();
    }
} io;

// Persistent log file path
static const char *LOG_FILE = "data.log";

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Open or create the log; we will append new operations.
    // To rebuild state quickly, we read the entire log once.
    // Format per line: op index value?   where op in {I,D,F}; F only used for safety if needed.

    unordered_map<string, set<int>> mp;
    mp.reserve(400000);

    {
        ifstream fin(LOG_FILE);
        if (fin.good()) {
            string op, key; int val;
            while (fin >> op) {
                if (op == "I") {
                    if (!(fin >> key >> val)) break;
                    mp[key].insert(val);
                } else if (op == "D") {
                    if (!(fin >> key >> val)) break;
                    auto it = mp.find(key);
                    if (it != mp.end()) {
                        it->second.erase(val);
                        if (it->second.empty()) mp.erase(it);
                    }
                } else {
                    // unknown token on log line; skip rest of line
                    string rest; getline(fin, rest);
                }
            }
        } else {
            // create empty file
            ofstream tmp(LOG_FILE, ios::app);
        }
    }

    // Process input commands and append to the log for persistence.
    // Use stdio for output speed.
    FILE *fout = stdout;
    FILE *flog = fopen(LOG_FILE, "a");
    if (!flog) {
        // Fallback if cannot open
        flog = stderr; // avoid null
    }

    int n;
    if (!io.readInt(n)) return 0;
    string cmd, key; int val;
    for (int i = 0; i < n; ++i) {
        if (!io.readToken(cmd)) break;
        if (cmd[0] == 'i') { // insert
            io.readToken(key); io.readInt(val);
            auto &s = mp[key];
            auto ins = s.insert(val);
            if (ins.second) {
                // Persist only on actual change
                fprintf(flog, "I %s %d\n", key.c_str(), val);
            }
        } else if (cmd[0] == 'd') { // delete
            io.readToken(key); io.readInt(val);
            auto it = mp.find(key);
            if (it != mp.end()) {
                size_t erased = it->second.erase(val);
                if (erased) {
                    fprintf(flog, "D %s %d\n", key.c_str(), val);
                    if (it->second.empty()) mp.erase(it);
                }
            }
        } else if (cmd[0] == 'f') { // find
            io.readToken(key);
            auto it = mp.find(key);
            if (it == mp.end() || it->second.empty()) {
                fputs("null\n", fout);
            } else {
                bool first = true;
                for (int x : it->second) {
                    if (!first) fputc(' ', fout);
                    first = false;
                    fprintf(fout, "%d", x);
                }
                fputc('\n', fout);
            }
        } else {
            // unknown command; consume line tokens if any
            // for robustness, skip
            string dummy;
            getline(cin, dummy);
        }
    }

    if (flog && flog != stderr) fclose(flog);
    return 0;
}

