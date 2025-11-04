#include <cassert>
#include <cstdarg>
#include <iomanip>
#include <cstdint>
#include <iostream>
#include <memory>
#include <limits>
#include <optional>
#include <array>
#include <random>
#include <type_traits>

#include <set>

template < typename T >
struct Ref {
    size_t size() const { return _data.size(); }
    const T* find(const T& value) const {
        auto it = _data.find(value);
        if (it == _data.end()) return nullptr;
        return &*it;
    }
    bool insert(const T& value) { return _data.insert(value).second; }
    bool erase(const T& value) { return _data.erase(value); }

    auto begin() const { return _data.begin(); }
    auto end() const { return _data.end(); }

private:
    std::set<T> _data;
};


namespace config {
    // Enable to check that the tree is AVL balanced.
    inline constexpr bool CHECK_DEPTH = true;

    // Disable if your implementation does not have parent pointers
    inline constexpr bool PARENT_POINTERS = true;
}

template < typename T >
struct Tree {

    struct Node {
        Node* parent;
        Node* left;
        Node* right;
        T value;
        int balance;

        Node() {}
        Node(Node *parent, Node *left, Node *right, T value)
            : parent(parent), left(left), right(right), value(value), balance(0) {}
    };

    ~Tree() {
        deleteTree(root);
    }

    size_t size() const {
        return tree_size;
    }

    const T* find(const T& value) const {
        Node* found = find_internal(value);

        if (!found || found->value != value) {
            return nullptr;
        }

        return &found->value;
    }

    bool insert(T value) {
        Node* found = find_internal(value);

        if (!found) {
            root = new Node(nullptr, nullptr, nullptr, value);
            tree_size++;
            return true;
        }

        if (found->value == value) {
            return false;
        }

        Node* newNode = new Node(found, nullptr, nullptr, value);

        if (value < found->value) {
            found->left = newNode;
        } else {
            found->right = newNode;
        }

        tree_size++;
        updateDepthsInsert(newNode);

        return true;
    }

    bool erase(const T& value) {
        Node* found = find_internal(value);

        if (!found || found->value != value) {
            return false;
        }

        erase_internal(found);
        tree_size--;
        return true;
    }

    struct TesterInterface {
        static const Node *root(const Tree *t) { return t->root; }
        static const Node *parent(const Node *n) { return n->parent; }
        static const Node *right(const Node *n) { return n->right; }
        static const Node *left(const Node *n) { return n->left; }
        static const T& value(const Node *n) { return n->value; }
    };

    void print(std::stringstream &str) {
        print("", root, false, str);
    }

private:

    void deleteTree(Node* curr) {
        if (!curr) {
            return;
        }
        deleteTree(curr->left);
        deleteTree(curr->right);
        delete curr;
    }

    Node* rotateRight(Node* node) {
        Node* a = node->left->left;
        Node* b = node->left->right;
        Node* c = node->right;
        Node* y = node->left;

        if (node->parent) {
            if (node->parent->left == node) {
                node->parent->left = y;
            } else {
                node->parent->right = y;
            }
        }

        y->parent = node->parent;
        y->left = a;
        if (a) a->parent = y;
        y->right = node;
        node->parent = y;
        node->left = b;
        if (b) b->parent = node;
        node->right = c;
        if (c) c->parent = node;

        y->balance = 0;
        node->balance = 0;

        return y;
    }

    Node* rotateLeft(Node* node) {
        Node* a = node->left;
        Node* b = node->right->left;
        Node* c = node->right->right;
        Node* y = node->right;

        if (node->parent) {
            if (node->parent->left == node) {
                node->parent->left = y;
            } else {
                node->parent->right = y;
            }
        }

        y->parent = node->parent;
        y->left = node;
        node->parent = y;
        y->right = c;
        if (c) c->parent = y;
        node->left = a;
        if (a) a->parent = node;
        node->right = b;
        if (b) b->parent = node;

        y->balance = 0;
        node->balance = 0;

        return y;
    }

    Node* rotateLR(Node* node) {
        Node* y = node->left;
        Node* z = y->right;
        Node* a = y->left;
        Node* b = z->left;
        Node* c = z->right;
        Node* d = node->right;

        int zBalance = z->balance;

        if (node->parent) {
            if (node->parent->left == node) {
                node->parent->left = z;
            } else {
                node->parent->right = z;
            }
        }

        z->parent = node->parent;
        z->left = y;
        y->parent = z;
        z->right = node;
        node->parent = z;

        y->left = a;
        if (a) a->parent = y;
        y->right = b;
        if (b) b->parent = y;

        node->left = c;
        if (c) c->parent = node;
        node->right = d;
        if (d) d->parent = node;

        z->balance = 0;
        z->left->balance = 0;
        z->right->balance = 0;
        if (zBalance == 1) {
            z->left->balance = -1;
        } else if (zBalance == -1) {
            z->right->balance = 1;
        }

        return z;
    }

    Node* rotateRL(Node* node) {
        Node* y = node->right;
        Node* z = y->left;
        Node* a = node->left;
        Node* b = z->left;
        Node* c = z->right;
        Node* d = y->right;

        int zBalance = z->balance;

        if (node->parent) {
            if (node->parent->left == node) {
                node->parent->left = z;
            } else {
                node->parent->right = z;
            }
        }

        z->parent = node->parent;
        z->left = node;
        node->parent = z;
        z->right = y;
        y->parent = z;

        node->left = a;
        if (a) a->parent = node;
        node->right = b;
        if (b) b->parent = node;

        y->left = c;
        if (c) c->parent = y;
        y->right = d;
        if (d) d->parent = y;

        z->balance = 0;
        z->left->balance = 0;
        z->right->balance = 0;
        if (zBalance == 1) {
            z->left->balance = -1;
        } else if (zBalance == -1) {
            z->right->balance = 1;
        }

        return z;
    }

    void updateDepthsDelete(Node* start, bool fromLeft) {
        Node* curr = start;
        Node* prev = fromLeft ? curr->right : curr->left;

        while (curr) {
            if (fromLeft) {
                if (curr->balance == -1) {
                    curr->balance = 0;
                } else if (curr->balance == 0) {
                    curr->balance = 1;
                    break;
                } else {
                    // curr balance = 1
                    bool flag = curr == root;
                    if (prev->balance == 1) {
                        curr = rotateLeft(curr);
                    } else if (prev->balance == 0) {
                        curr = rotateLeft(curr);
                        curr->balance = -1;
                        curr->left->balance = 1;
                        if (flag) root = curr;
                        break;
                    } else {
                        // prev balance = -1
                        curr = rotateRL(curr);
                    }
                    if (flag) root = curr;
                }
            } else {
                if (curr->balance == 1) {
                    curr->balance = 0;
                } else if (curr->balance == 0) {
                    curr->balance = -1;
                    break;
                } else {
                    // curr balance = -1
                    bool flag = curr == root;
                    if (prev->balance == -1) {
                        curr = rotateRight(curr);
                    } else if (prev->balance == 0) {
                        curr = rotateRight(curr);
                        curr->balance = 1;
                        curr->right->balance = -1;
                        if (flag) root = curr;
                        break;
                    } else {
                        // prev balance = 1
                        curr = rotateLR(curr);
                    }
                }
            }

            if (curr->parent) {
                fromLeft = curr->parent->left == curr;
                prev = fromLeft ? curr->parent->right : curr->parent->left;
            }
            curr = curr->parent;
        }
    }

    void updateDepthsInsert(Node* node) {
        Node* curr = node;
        curr->balance = 0;
        Node* prev = curr;
        curr = curr->parent;

        while (curr) {
            if (curr->left == prev) {
                if (curr->balance == 1) {
                    curr->balance = 0;
                    break;
                } else if (curr->balance == 0) {
                    curr->balance = -1;
                } else {
                    // curr balance = -1
                    bool flag = curr == root;
                    if (prev->balance == -1) {
                        curr = rotateRight(curr);
                    } else {
                        // prev balance = 1
                        curr = rotateLR(curr);
                    }
                    if (flag) root = curr;
                    break;
                }
            } else {
                if (curr->balance == -1) {
                    curr->balance = 0;
                    break;
                } else if (curr->balance == 0) {
                    curr->balance = 1;
                } else {
                    bool flag = curr == root;
                    // curr balance = 1
                    if (prev->balance == 1) {
                        curr = rotateLeft(curr);
                    } else {
                        // prev balance = -1
                        curr = rotateRL(curr);
                    }
                    if (flag) root = curr;
                    break;
                }
            }

            prev = curr;
            curr = curr->parent;
        }
    }

    Node* successor(Node* node) {
        if (!node) {
            return nullptr;
        }
        Node* curr = node->right;
        while (curr->left) {
            curr = curr->left;
        }
        return curr;
    }

    void erase_internal(Node* node) {
        if (!(node->left && node->right)) {
            Node* child = node->right ? node->right : node->left;
            Node* parent = node->parent;
            bool fromLeft = false;

            if (!parent) {
                if (child) child->parent = parent;
            } else if (parent->left == node) {
                fromLeft = true;
                parent->left = child;
                if (child) child->parent = parent;
            } else {
                parent->right = child;
                if (child) child->parent = parent;
            }

            delete node;
            updateDepthsDelete(parent, fromLeft);

        } else {
            Node* succNode = successor(node);
            T tmp = succNode->value;
            succNode->value = node->value;
            node->value = tmp;
            erase_internal(succNode);
        }
    }

    Node* find_internal(const T &value) const {
        Node* curr = root;

        while (curr) {
            if (value < curr->value) {
                if (curr->left) {
                    curr = curr->left;
                } else {
                    break;
                }
            } else if (value > curr->value) {
                if (curr->right) {
                    curr = curr->right;
                } else {
                    break;
                }
            } else {
                break;
            }
        }
        return curr;
    }

    void print(const std::string &prefix, const Node* node, bool isLeft, std::stringstream &str) {
        if (node != nullptr) {
            str << prefix;
            str << (isLeft ? "├──" : "└──" );
            str << node->value << " balance: " << node->balance << std::endl;

            // enter the next tree level - left and right branch
            print(prefix + (isLeft ? "│   " : "    "), node->left, true, str);
            print(prefix + (isLeft ? "│   " : "    "), node->right, false, str);
        }
    }

    Node* root = nullptr;
    size_t tree_size = 0;
};

struct TestFailed : std::runtime_error {
    using std::runtime_error::runtime_error;
};

std::string fmt(const char *f, ...) {
    va_list args1;
    va_list args2;
    va_start(args1, f);
    va_copy(args2, args1);

    std::string buf(vsnprintf(nullptr, 0, f, args1), '\0');
    va_end(args1);

    vsnprintf(buf.data(), buf.size() + 1, f, args2);
    va_end(args2);

    return buf;
}

template < typename T >
struct Tester {
    Tester() = default;

    void size() const {
        size_t r = ref.size();
        size_t t = tested.size();
        if (r != t) {
            throw TestFailed(fmt("Size: got %zu but expected %zu.", t, r));
        }
    }

    void print() {
        tested.print();
    }

    void find(const T& x) const {
        auto r = ref.find(x);
        auto t = tested.find(x);
        bool found_r = r != nullptr;
        bool found_t = t != nullptr;

        if (found_r != found_t) {
            _throw("Find mismatch", found_r);
        }
        if (found_r && *t != x) {
            throw TestFailed("Find: found different value");
        }
    }

    void insert(const T& x, bool check_tree_ = false) {
        auto succ_r = ref.insert(x);
        auto succ_t = tested.insert(x);
        if (succ_r != succ_t) {
            _throw("Insert mismatch", succ_r);
        }
        size();
        if (check_tree_) {
            check_tree();
        }
    }

    void erase(const T& x, bool check_tree_ = false) {
        std::stringstream str;
        //str << "Erasing " << x << "..." << std::endl;
        //str << "Before erasing:" << std::endl;
        tested.print(str);
        bool succ_r = ref.erase(x);
        auto succ_t = tested.erase(x);

        //str << "After erasing:" << std::endl;
        //tested.print(str);

        if (succ_t) {
            //std::cout << str.str();
        }

        if (succ_r != succ_t) {
            _throw("Erase mismatch", succ_r);
        }
        size();
        if (check_tree_) {
            check_tree();
        }
    }

    struct NodeCheckResult {
        const T* min = nullptr;
        const T* max = nullptr;
        int depth = -1;
        size_t size = 0;
    };

    void check_tree() const {
        using TI = typename Tree<T>::TesterInterface;
        auto ref_it = ref.begin();
        bool check_value_failed = false;
        auto check_value = [&](const T& v) {
            if (check_value_failed) {
                return;
            }
            check_value_failed = (ref_it == ref.end() || *ref_it != v);
            if (!check_value_failed) {
                ++ref_it;
            }
        };

        auto r = check_node(TI::root(&tested), decltype(TI::root(&tested))(nullptr), check_value);
        size_t t_size = tested.size();

        if (t_size != r.size) {
            throw TestFailed(
                fmt("Check tree: size() reports %zu but expected %zu.", t_size, r.size));
        }

        if (check_value_failed) {
            throw TestFailed(
                "Check tree: element mismatch");
        }
        size();
    }

    template < typename Node, typename F >
    NodeCheckResult check_node(const Node* n, const Node* p, F& check_value) const {
        if (!n) {
            return {};
        }

        using TI = typename Tree<T>::TesterInterface;
        if constexpr(config::PARENT_POINTERS) {
            if (TI::parent(n) != p) {
                throw TestFailed("Parent mismatch.");
            }
        }

        auto l = check_node(TI::left(n), n, check_value);
        check_value(TI::value(n));
        auto r = check_node(TI::right(n), n, check_value);

        if (l.max && !(*l.max < TI::value(n))) {
            throw TestFailed("Max of left subtree is too big.");
        }
        if (r.min && !(TI::value(n) < *r.min)) {
            throw TestFailed("Min of right subtree is too small.");
        }

        if (config::CHECK_DEPTH && abs(l.depth - r.depth) > 1) {
            std::cout << "failed on node: " << TI::value(n) << std::endl;
            throw TestFailed(fmt(
                "Tree is not avl balanced: left depth %i and right depth %i.",
                l.depth, r.depth
            ));
        }

        return {
            l.min ? l.min : &TI::value(n),
            r.max ? r.max : &TI::value(n),
            std::max(l.depth, r.depth) + 1,
            1 + l.size + r.size
        };
    }

    static void _throw(const char *msg, bool s) {
        throw TestFailed(fmt("%s: ref %s.", msg, s ? "succeeded" : "failed"));
    }

    Tree<T> tested;
    Ref<T> ref;
};


void test_insert() {
    Tester<int> t;

    for (int i = 0; i < 10; i++) {
        t.insert(i, true);
    }
    for (int i = -10; i < 20; i++) {
        t.find(i);
    }

    for (int i = 0; i < 10; i++) {
        t.insert((1 + i * 7) % 17, true);
    }
    for (int i = -10; i < 20; i++) {
        t.find(i);
    }
}

void test_erase() {
    Tester<int> t;

    for (int i = 0; i < 10; i++) {
        t.insert((1 + i * 7) % 17, true);
    }
    for (int i = -10; i < 20; i++) {
        t.find(i);
    }

    for (int i = 3; i < 22; i += 2) {
        t.erase(i, true);
    }
    for (int i = -10; i < 20; i++) {
        t.find(i);
    }

    //std::cout << "Second erase..." << std::endl;

    for (int i = 0; i < 10; i++) {
        t.insert((1 + i * 13) % 17 - 8, true);
    }
    for (int i = -10; i < 20; i++) {
        t.find(i);
    }

    for (int i = -4; i < 10; i++) {
        t.erase(i, true);
    }
    for (int i = -10; i < 20; i++) {
        t.find(i);
    }
}

enum RandomTestFlags : unsigned {
    SEQ = 1, NO_ERASE = 2, CHECK_TREE = 4
};

void test_random(size_t size, unsigned flags = 0) {
    Tester<size_t> t;
    std::mt19937 my_rand(24707 + size);

    bool seq = flags & SEQ;
    bool erase = !(flags & NO_ERASE);
    bool check_tree = flags & CHECK_TREE;

    for (size_t i = 0; i < size; i++) {
        t.insert(seq ? 2 * i : my_rand() % (3 * size), check_tree);
    }

    t.check_tree();

    for (size_t i = 0; i < 3 * size + 1; i++) {
        t.find(i);
    }

    for (size_t i = 0; i < 30 * size; i++) {
        switch (my_rand() % 5) {
            case 1:
                t.insert(my_rand() % (3 * size), check_tree);
                break;
            case 2:
                if (erase) t.erase(my_rand() % (3 * size), check_tree);
                break;
            default:
                t.find(my_rand() % (3 * size));
        }
    }
    t.check_tree();
}

int main() {
    Tree<int> test;
    for (int i = 6; i < 11; ++i) {
        test.insert(i);
    }

    for (int i = 5; i > 0; --i) {
        test.insert(i);
    }

    try {
        std::cout << "Insert test..." << std::endl;
        test_insert();

        std::cout << "Erase test..." << std::endl;
        test_erase();

        std::cout << "Tiny random test..." << std::endl;
        test_random(20, CHECK_TREE);

        std::cout << "Small random test..." << std::endl;
        test_random(200, CHECK_TREE);

        std::cout << "Big random test..." << std::endl;
        test_random(50'000);

        std::cout << "Big sequential test..." << std::endl;
        test_random(50'000, SEQ);

        std::cout << "All tests passed." << std::endl;
    } catch (const TestFailed& e) {
        std::cout << "Test failed: " << e.what() << std::endl;
    }
}
