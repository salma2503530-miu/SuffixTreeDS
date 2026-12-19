#pragma once
#include <map>
#include <vector>
using namespace std;
class SuffixTree {
public:
    struct Node {
        int start, end; //end=index+1, leaf end=-1
        int link; //suffix link
        map<int, int> next; //key=first char of edge, value=child node index
        Node(int s, int e):
        start(s), end(e), link(0) {}
    };

    SuffixTree(const vector<int>& input): 
    activeNode(0), activeEdge(0), activeLength(0), remaining(0) {
        nodes.push_back(Node(-1, -1));
        for (size_t i = 0; i < input.size(); i++) {
        extend(input[i]);
    }
    }

    Node& node(int i) { return nodes[i]; }
    int size() const { return (int)nodes.size(); }
    int edgeLength(int i) const {
        int end = nodes[i].end == -1 ? (int)text.size() : nodes[i].end;
        return end - nodes[i].start;
    }

private:
    vector<Node> nodes;
    vector<int> text;
    int activeNode, activeEdge, activeLength, remaining;
    int newNode(int start, int end) {
        nodes.push_back(Node(start, end));
        return (int)nodes.size() - 1;
    }

    //one phase of ukkonen's algorithm
    void extend(int c) {
        text.push_back(c);
        int pos = (int)text.size() - 1;
        int lastInternal = 0;
        remaining++;

        while (remaining > 0) {
            if (activeLength == 0) activeEdge = pos;
            int symbol = text[activeEdge];

            if (!nodes[activeNode].next.count(symbol)) {
                int leaf = newNode(pos, -1);
                nodes[activeNode].next[symbol] = leaf;
                if (lastInternal) { nodes[lastInternal].link = activeNode; lastInternal = 0; }
            } else {
                int child = nodes[activeNode].next[symbol];
                int len = edgeLength(child);
                if (activeLength >= len) {
                    activeEdge += len;
                    activeLength -= len;
                    activeNode = child;
                    continue;
                }
                if (text[nodes[child].start + activeLength] == c) {
                    if (lastInternal) nodes[lastInternal].link = activeNode;
                    activeLength++;
                    break;
                }
                int split = newNode(nodes[child].start, nodes[child].start + activeLength);
                nodes[activeNode].next[symbol] = split;
                int leaf = newNode(pos, -1);
                nodes[split].next[c] = leaf;
                nodes[child].start += activeLength;
                nodes[split].next[text[nodes[child].start]] = child;
                if (lastInternal) nodes[lastInternal].link = split;
                lastInternal = split;
            }

            remaining--;
            if (activeNode == 0 && activeLength > 0) {
                activeLength--;
                activeEdge = pos - remaining + 1;
            } else if (activeNode != 0) {
                activeNode = nodes[activeNode].link;
            }
        }
    }
};