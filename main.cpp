#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <chrono>
#include <random>
using namespace std;
using namespace chrono;
struct AVLNode {
	int key;
	AVLNode* left;
	AVLNode* right;
	int height;
	AVLNode(int k) : key(k), left(nullptr), right(nullptr), height(1) {};
};
class AVLTree {
private:
	AVLNode* root;
	int height(AVLNode* node) {
		return node ? node->height : 0;
	}
	int balanceFactor(AVLNode* node) {
		return height(node->left) - height(node->right);
	}
	void updateHeight(AVLNode* node) {
		node->height = 1 + max(height(node->left), height(node->right));
	} 
	AVLNode* rightRotate(AVLNode* y) {
		AVLNode* x = y->left;
		AVLNode* T2 = x->right;
		x->right = y;
		y->left = T2;
		updateHeight(y);
		updateHeight(x);
		return x;
	} 
	AVLNode* leftRotate(AVLNode* x) {
		AVLNode* y = x->right;
		AVLNode* T2 = y->left;
		y->left = x;
		x->right = T2;
		updateHeight(x);
		updateHeight(y);
		return y;
	} 
	AVLNode* balance(AVLNode* node) {
		if (node == nullptr) return nullptr;
		updateHeight(node);
		int bf = balanceFactor(node);
		if (bf > 1) {
			if (balanceFactor(node->left) < 0) {
				node->left = leftRotate(node->left);
			} return rightRotate(node);
		}
		else if (bf < -1) {
			if (balanceFactor(node->right) > 0) {
				node->right = rightRotate(node->right);
			} return leftRotate(node);
		} return node;
	}
	AVLNode* insert(AVLNode* node, int key) {
		if (node == nullptr) return new AVLNode(key);
		if (key < node->key) node->left = insert(node->left, key);
		else if (key > node->key) node->right = insert(node->right, key);
		else return node;
		return balance(node);
	} 
	AVLNode* find(AVLNode* node, int key) {
		if (node == nullptr) return nullptr;
		if (key == node->key) return node; 
		if (key < node->key) return find(node->left, key);
		return find(node->right, key);
	}
	AVLNode* minNode(AVLNode* node) {
		while (node->left != nullptr) node = node->left;
		return node;
	} 
	AVLNode* remove(AVLNode* node, int key) {
		if (node == nullptr) return nullptr;
		if (key < node->key) node->left = remove(node->left, key);
		else {
			if (node->left == nullptr || node->right == nullptr) {
				AVLNode* child = node->left ? node->left : node->right;
				delete node;
				return child; 
			}
			AVLNode* succ = minNode(node->right);
			node->key = succ->key; 
			node->right = remove(node->right, succ->key);
		} return balance(node);
	} 
	void inOrder(AVLNode* node) {
		if (node == nullptr) return;
		inOrder(node->left);
		cout << node->key << " ";
		inOrder(node->right);
	} 
	void printTree(AVLNode* node, int level = 0) {
		if (node == nullptr) return;
		printTree(node->right, level + 1);
		for (int i = 0; i < level; i++) cout << " ";
		cout << node->key << " (h=" << node->height << ", bf=" <<
			balanceFactor(node) << ")" << endl;
		printTree(node->left, level + 1);
	} 
	void destroy(AVLNode* node) {
		if (node == nullptr) return;
		destroy(node->left);
		destroy(node->right);
		delete node;
	}
public: 
	AVLTree() :root(nullptr) {} 
	~AVLTree() { destroy(root); } 

	void insert(int key) { root = insert(root, key); }
	bool contains(int key) { return find(root, key) != nullptr;	}
	void remove(int key) { root = remove(root, key); }

	void print() {
		cout << "AVL-tree:" << endl;
		printTree(root);
		cout << endl;
	}
	void printInOrder() {
		inOrder(root);
		cout << endl;
	}
};

class Trie {
private:
	struct TrieNode { 
		TrieNode* children[26];
		bool isEndOfWord;
		TrieNode() : isEndOfWord(false) {
			for (int i = 0; i < 26; i++) children[i] = nullptr;
		}
	};
	TrieNode* root;
	void destroy(TrieNode* node) { 
		if (node == nullptr) return;
		for (int i = 0; i < 26; i++) destroy(node->children[i]);
		delete node;
	}
public:
	Trie() : root(new TrieNode()) {} 
	~Trie() { destroy(root); }

	void insert(const string& word) {
		TrieNode* cur = root;
		for (char ch : word) {
			int idx = ch - 'a';
			if (cur->children[idx] == nullptr)
				cur->children[idx] = new TrieNode();
			cur = cur->children[idx];
		}
		cur->isEndOfWord = true;
	}

	bool search(const string& word) {
		TrieNode* cur = root;
		for (char ch : word) {
			int idx = ch - 'a';
			if (cur->children[idx] == nullptr) return false;
			cur = cur->children[idx];
		}
		return cur->isEndOfWord;
	}

	bool startsWith(const string& prefix) {
		TrieNode* cur = root;
		for (char ch : prefix) {
			int idx = ch - 'a';
			if (cur->children[idx] == nullptr) return false;
			cur = cur->children[idx];
		}
		return true;
	}

	string longestPrefixOf(const string& word) {
		TrieNode* cur = root;
		string longest = "";
		string built = "";
		for (char ch : word) {
			int idx = ch - 'a';
			if (cur->children[idx] == nullptr) break;
			cur = cur->children[idx];
			built += ch;
			if (cur->isEndOfWord) longest = built;
		}
		return longest;
	}
};

struct BSTNode { 
	int key;
	BSTNode* left;
	BSTNode* right;
	BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};
class BST {
private:
	BSTNode* root;

	void insertIterative(int key) {
		if (root == nullptr) {
			root = new BSTNode(key);
			return;
		}
		BSTNode* current = root;
		while (true) {
			if (key < current->key) {
				if (current->left == nullptr) {
					current->left = new BSTNode(key);
					break;
				}
				current = current->left;
			}
			else {
				if (current->right == nullptr) {
					current->right = new BSTNode(key);
					break;
				}
				current = current->right;
			}
		}
	}

	BSTNode* find(BSTNode* node, int key) {
		while (node != nullptr && node->key != key)
			node = (key < node->key) ? node->left : node->right;
		return node;
	}

	void destroy(BSTNode* node) {
		if (node == nullptr) return;

		vector<BSTNode*> nodes;
		nodes.push_back(node);

		for (size_t i = 0; i < nodes.size(); ++i) {
			if (nodes[i]->left != nullptr) nodes.push_back(nodes[i]->left);
			if (nodes[i]->right != nullptr) nodes.push_back(nodes[i]->right);
		}

		for (BSTNode* n : nodes) {
			delete n;
		}
	}

public:
	BST() : root(nullptr) {}
	~BST() { destroy(root); }

	void insert(int key) { insertIterative(key); } 
	bool contains(int key) { return find(root, key) != nullptr; }
};
void demoAVL() {
	cout << "Part 1. AVL-tree\n";
	AVLTree tree;
	for (int v : {10, 20, 30, 40, 50, 25}) {
		cout << "\nInsert " << v << ":\n";
		tree.insert(v);
		tree.print();
	}
	cout << "\nIn-order: ";
	tree.printInOrder();

	cout << "\nSearch: contains(25)=" << tree.contains(25)
		<< ", contains(35)=" << tree.contains(35) << "\n";

	cout << "\nRemove 20:\n";
	tree.remove(20);
	tree.print();
	cout << "In-order after removes: ";
	tree.printInOrder();
}

void demoTrie() {
	cout << "\nPart 2. Trie\n";
	Trie trie;
	for (string w : {"cat", "car", "dog", "cart", "catfish", "carpet"})
		trie.insert(w);

	cout << "search(\"cat\"):    " << trie.search("cat") << "\n";
	cout << "search(\"cattle\"): " << trie.search("cattle") << "\n";
	cout << "startsWith(\"ca\"): " << trie.startsWith("ca") << "\n";
	cout << "startsWith(\"ba\"): " << trie.startsWith("ba") << "\n";

	cout << "longestPrefixOf(\"cartoon\"):  \""
		<< trie.longestPrefixOf("cartoon") << "\"\n";
	cout << "longestPrefixOf(\"catfishy\"): \""
		<< trie.longestPrefixOf("catfishy") << "\"\n"; 
	cout << "longestPrefixOf(\"dogma\"):    \""
		<< trie.longestPrefixOf("dogma") << "\"\n";
	cout << "longestPrefixOf(\"xyz\"):      \""
		<< trie.longestPrefixOf("xyz") << "\"\n";
}

void benchmark() {
	cout << "\nPart 3. AVL vs BST\n";
	cout << "N\t\tBST(sort)\tAVL(sort)\tBST(rand)\tAVL(rand)\n";

	for (int N : {1000, 5000, 10000}) {
		vector<int> sorted(N), random_(N);
		for (int i = 0; i < N; i++) sorted[i] = i;
		mt19937 rng(42);
		for (int i = 0; i < N; i++) random_[i] = rng() % (N * 10);

		auto timeInsert = [](auto& tree, const vector<int>& data) {
			auto t0 = high_resolution_clock::now();
			for (int x : data) tree.insert(x);
			return duration_cast<microseconds>(
				high_resolution_clock::now() - t0).count();
			};

		BST bstS; AVLTree avlS;
		long tb_s = timeInsert(bstS, sorted);
		long ta_s = timeInsert(avlS, sorted);

		BST bstR; AVLTree avlR;
		long tb_r = timeInsert(bstR, random_);
		long ta_r = timeInsert(avlR, random_);

		cout << N << "\t\t" << tb_s << "msc\t\t" << ta_s << "msc\t\t"
			<< tb_r << "msc\t\t" << ta_r << "msc\n";
	}
}

int main() {
	demoAVL();
	demoTrie();
	benchmark();
	return 0;
}