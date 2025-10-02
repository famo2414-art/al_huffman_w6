#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>

using namespace std;

// Node structure for Huffman tree
struct Node
{
  char ch;     // Character (leaf) or '\0' (internal)
  int freq;    // Frequency
  int id;      // For deterministic tie-breaking
  Node *left;  // Left child (0)
  Node *right; // Right child (1)
  Node(char c, int f, int i) : ch(c), freq(f), id(i), left(nullptr), right(nullptr) {}
};

// Comparator for min-heap: prioritize lower freq, then lower id
struct Cmp
{
  bool operator()(const Node *a, const Node *b) const
  {
    if (a->freq != b->freq)
      return a->freq > b->freq;
    return a->id > b->id; // Stable tie-breaking
  }
};

// Check if node is a leaf
static inline bool isLeaf(const Node *n) { return n && !n->left && !n->right; }

// Free tree memory to prevent leaks
void freeTree(Node *root)
{
  if (!root)
    return;
  freeTree(root->left);
  freeTree(root->right);
  delete root;
}

// Preorder traversal to collect codes
void preorderCodes(Node *root, string &path, vector<string> &out, bool debug = false)
{
  if (!root)
    return;
  if (debug)
  {
    cout << "[Debug] Node: " << (root->ch == '\0' ? "Internal" : string(1, root->ch))
         << ", Freq: " << root->freq << ", Code: " << path << endl;
  }
  if (isLeaf(root))
  {
    out.push_back(path.empty() ? "0" : path); // Handle n=1 edge case
    return;
  }
  path.push_back('0');
  preorderCodes(root->left, path, out, debug);
  path.pop_back();
  path.push_back('1');
  preorderCodes(root->right, path, out, debug);
  path.pop_back();
}

// Build Huffman tree with tie-breaking
Node *buildHuffmanTree(const string &S, const vector<int> &f)
{
  if (S.empty() || S.size() != f.size())
  {
    cerr << "Error: Invalid input (empty string or size mismatch)" << endl;
    return nullptr;
  }
  for (int freq : f)
  {
    if (freq <= 0)
    {
      cerr << "Error: Non-positive frequency" << endl;
      return nullptr;
    }
  }
  priority_queue<Node *, vector<Node *>, Cmp> pq;
  int nextId = 0;
  for (size_t i = 0; i < S.size(); ++i)
  {
    pq.push(new Node(S[i], f[i], nextId++));
  }
  while (pq.size() > 1)
  {
    Node *a = pq.top();
    pq.pop();
    Node *b = pq.top();
    pq.pop();
    Node *left = (b->freq < a->freq || (b->freq == a->freq && b->id < a->id)) ? b : a;
    Node *right = (left == b) ? a : b;
    Node *parent = new Node('\0', left->freq + right->freq, nextId++);
    parent->left = left;
    parent->right = right;
    pq.push(parent);
  }
  return pq.empty() ? nullptr : pq.top();
}

// Parse space- or comma-separated integers, allow trailing whitespace
bool readExactlyNInts(vector<int> &out, int n)
{
  out.clear();
  string line;
  getline(cin, line);
  if (line.empty())
    getline(cin, line); // Handle leftover newline
  replace(line.begin(), line.end(), ',', ' ');
  istringstream iss(line);
  int x;
  while (iss >> x)
    out.push_back(x);
  return (int)out.size() == n; // Only check count, allow trailing spaces
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cout << "Enter number of characters: ";
  if (!(cin >> n) || n <= 0)
  {
    cerr << "Invalid n.\n";
    return 1;
  }

  string S;
  cout << "Enter characters (no spaces): ";
  cin >> S;
  if ((int)S.size() != n)
  {
    cerr << "S length must equal n.\n";
    return 1;
  }

  cout << "Enter frequencies (space- or comma-separated): ";
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  vector<int> f;
  if (!readExactlyNInts(f, n))
  {
    cerr << "Please enter exactly " << n << " integers.\n";
    return 1;
  }

  Node *root = buildHuffmanTree(S, f);
  if (!root)
    return 1;

  vector<string> codes;
  string path;
  preorderCodes(root, path, codes, false); // Debug off for clean output

  // Print codes in required format
  for (size_t i = 0; i < codes.size(); ++i)
  {
    if (i)
      cout << ' ';
    cout << codes[i];
  }
  cout << '\n';

  freeTree(root); // Clean up memory
  return 0;
}