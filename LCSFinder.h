#pragma once
#include <string>
#include <vector>
#include "SuffixTree.h"
using namespace std;

struct LCSResult {
    string substring;
    int posA, posB; //0-based start positions (-1 if nothing in common)
    int nodeCount;
};

class LCSFinder {
public:
    static LCSResult find(const string& a, const string& b) {
        vector<int> s;
        for (size_t i = 0; i < a.size(); i++) s.push_back((unsigned char)a[i]);
        s.push_back(256); //end of A
        for (size_t i = 0; i < b.size(); i++) s.push_back((unsigned char)b[i]);
        s.push_back(257); //end of B

        SuffixTree tree(s);
        int n = tree.size(), total = (int)s.size();
        int lenA = (int)a.size(), startB = lenA + 1;

        //iterative BFS, root first
        vector<int> order(1, 0), depth(n, 0), parent(n, -1);
        for (size_t i = 0; i < order.size(); i++) {
            int u = order[i];
            for (const auto& edge : tree.node(u).next) {
                int v = edge.second;
                parent[v] = u;
                depth[v] = depth[u] + tree.edgeLength(v);
                order.push_back(v);
            }
        }

        //children before parents
        vector<int> inA(n, -1), inB(n, -1);
        LCSResult r = { "", -1, -1, n };
        int best = 0;

        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            if (tree.node(u).next.empty()) { //leaf=one suffix
                int suffix = total - depth[u];
                if (suffix < lenA) inA[u] = suffix;
                else if (suffix >= startB && suffix < total - 1) inB[u] = suffix - startB;
            } else if (inA[u] != -1 && inB[u] != -1 && depth[u] > best) {
                best = depth[u]; //deepest node shared by A and B
                r.posA = inA[u];
                r.posB = inB[u];
            }
            int p = parent[u];
            if (p != -1) {
                if (inA[u] != -1) inA[p] = inA[u];
                if (inB[u] != -1) inB[p] = inB[u];
            }
        }
        if (best > 0) r.substring = a.substr(r.posA, best);
        return r;
    }
};
