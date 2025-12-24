#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct Package {
    int trackingNumber;
    int priorityScore;
    string customerName;
    char zone;
};

struct BSTNode {
    Package data;
    BSTNode* left, * right;
    BSTNode(Package p) : data(p), left(nullptr), right(nullptr) {}
};

class ZoneBST {
public:
    BSTNode* root;
    ZoneBST() : root(nullptr) {}

    BSTNode* insert(BSTNode* node, Package p) {
        if (!node) return new BSTNode(p);
        if (p.trackingNumber < node->data.trackingNumber)
            node->left = insert(node->left, p);
        else
            node->right = insert(node->right, p);
        return node;
    }

    BSTNode* minValueNode(BSTNode* node) {
        BSTNode* current = node;
        while (current && current->left != nullptr)
            current = current->left;
        return current;
    }

    BSTNode* deleteNode(BSTNode* root, int trackingNumber) {
        if (!root) return root;
        if (trackingNumber < root->data.trackingNumber)
            root->left = deleteNode(root->left, trackingNumber);
        else if (trackingNumber > root->data.trackingNumber)
            root->right = deleteNode(root->right, trackingNumber);
        else {
            if (!root->left) {
                BSTNode* temp = root->right;
                delete root;
                return temp;
            }
            else if (!root->right) {
                BSTNode* temp = root->left;
                delete root;
                return temp;
            }
            BSTNode* temp = minValueNode(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data.trackingNumber);
        }
        return root;
    }

    void deliverPackage(int trackingNumber) {
        root = deleteNode(root, trackingNumber);
    }

    void printZoneOrder(BSTNode* node) {
        if (!node) return;
        printZoneOrder(node->left);
        cout << node->data.trackingNumber << " ";
        printZoneOrder(node->right);
    }
};

struct AVLNode {
    Package data;
    AVLNode* left, * right;
    int height;
    AVLNode(Package p) : data(p), left(nullptr), right(nullptr), height(1) {}
};

class GlobalAVL {
public:
    AVLNode* root;
    GlobalAVL() : root(nullptr) {}

    int getHeight(AVLNode* n) { return n ? n->height : 0; }
    int getBalance(AVLNode* n) { return n ? getHeight(n->left) - getHeight(n->right) : 0; }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        return y;
    }

    bool isLess(Package p1, Package p2) {
        if (p1.priorityScore != p2.priorityScore) return p1.priorityScore < p2.priorityScore;
        return p1.trackingNumber < p2.trackingNumber;
    }
    bool isGreater(Package p1, Package p2) {
        if (p1.priorityScore != p2.priorityScore) return p1.priorityScore > p2.priorityScore;
        return p1.trackingNumber > p2.trackingNumber;
    }

    AVLNode* insert(AVLNode* node, Package p) {
        if (!node) return new AVLNode(p);
        if (isLess(p, node->data)) node->left = insert(node->left, p);
        else if (isGreater(p, node->data)) node->right = insert(node->right, p);
        else return node;

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int bal = getBalance(node);

        if (bal > 1 && isLess(p, node->left->data)) return rightRotate(node);
        if (bal < -1 && isGreater(p, node->right->data)) return leftRotate(node);
        if (bal > 1 && isGreater(p, node->left->data)) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (bal < -1 && isLess(p, node->right->data)) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    AVLNode* minValueNode(AVLNode* node) {
        AVLNode* current = node;
        while (current->left != nullptr) current = current->left;
        return current;
    }

    AVLNode* deleteNode(AVLNode* root, Package p) {
        if (!root) return root;

        if (isLess(p, root->data))
            root->left = deleteNode(root->left, p);
        else if (isGreater(p, root->data))
            root->right = deleteNode(root->right, p);
        else {
            if (!root->left || !root->right) {
                AVLNode* temp = root->left ? root->left : root->right;
                if (!temp) { temp = root; root = nullptr; }
                else *root = *temp;
                delete temp;
            }
            else {
                AVLNode* temp = minValueNode(root->right);
                root->data = temp->data;
                root->right = deleteNode(root->right, temp->data);
            }
        }

        if (!root) return root;

        root->height = 1 + max(getHeight(root->left), getHeight(root->right));
        int bal = getBalance(root);
        if (bal > 1 && getBalance(root->left) >= 0) return rightRotate(root);
        if (bal > 1 && getBalance(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }
        if (bal < -1 && getBalance(root->right) <= 0) return leftRotate(root);
        if (bal < -1 && getBalance(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }
        return root;
    }

    void deliverPackage(Package p) {
        root = deleteNode(root, p);
    }

    void printInOrder(AVLNode* node) {
        if (!node) return;
        printInOrder(node->left);
        cout << "[" << node->data.priorityScore << "-" << node->data.trackingNumber << "] ";
        printInOrder(node->right);
    }
};

class CargoSystem {
public:
    ZoneBST bstZoneA, bstZoneB;
    GlobalAVL globalAVL;

    void newPackageArrival(int tn, int ps, string name, char zone) {
        Package p = { tn, ps, name, zone };
        if (zone == 'A') bstZoneA.root = bstZoneA.insert(bstZoneA.root, p);
        else bstZoneB.root = bstZoneB.insert(bstZoneB.root, p);
        globalAVL.root = globalAVL.insert(globalAVL.root, p);
    }

    void deliverPackage(int trackingNumber, int priorityScore, char zone) {
        if (zone == 'A') bstZoneA.deliverPackage(trackingNumber);
        else bstZoneB.deliverPackage(trackingNumber);

        Package p = { trackingNumber, priorityScore, "", zone };
        globalAVL.deliverPackage(p);

        cout << "Package " << trackingNumber << " delivered and removed from the system." << endl;
    }

    void showStatus() {
        cout << "\n       System Status" << endl;
        cout << "Zone A Delivery Plan(Tracking IDs): "; bstZoneA.printZoneOrder(bstZoneA.root); cout << endl;
        cout << "Zone B Delivery Plan(Tracking IDs): "; bstZoneB.printZoneOrder(bstZoneB.root); cout << endl;
        cout << "Global Priority List(Priority-ID): "; globalAVL.printInOrder(globalAVL.root); cout << endl;
    }
};

int main() {
    CargoSystem sys;

    sys.newPackageArrival(1203,90,"Ayse",'A');
    sys.newPackageArrival(1401,30,"Mehmet",'B');
    sys.newPackageArrival(1100,70,"Elif",'A');
    sys.newPackageArrival(1802,95,"Can",'B');
	sys.newPackageArrival(1305, 50, "Deniz", 'A');
	sys.newPackageArrival(1704, 80, "Fatma", 'B');
	sys.newPackageArrival(1506, 60, "Ahmet", 'A');
	sys.newPackageArrival(1607, 40, "Zeynep", 'B');

    sys.showStatus();

    cout << "\nDelivering package 1802." << endl;
    sys.deliverPackage(1802, 95, 'B');

    sys.showStatus();

    return 0;
}