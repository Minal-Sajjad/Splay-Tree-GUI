#include <windows.h>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

// Global counter to track performance (steps/comparisons)
int cost_counter = 0;

// Structure for Splay Tree Node
struct Node {
    int key;
    Node *left, *right;
};

// Function to create a new node
Node* newNode(int key) {
    Node* node = new Node();
    node->key = key;
    node->left = node->right = nullptr;
    return node;
}

// Function to perform Right Rotation
Node* rightRotate(Node* x) {
    Node* y = x->left;
    x->left = y->right;
    y->right = x;
    return y;
}

// Function to perform Left Rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    return y;
}

// Top-Down Splay Function: Moves the accessed key to the root
Node* splay(Node* root, int key) {
    if (root == nullptr || root->key == key) {
        cost_counter++; 
        return root;
    }

    if (root->key > key) {
        cost_counter++;
        if (root->left == nullptr) return root;

        // Zig-Zig (Left Left)
        if (root->left->key > key) {
            cost_counter++;
            root->left->left = splay(root->left->left, key);
            root = rightRotate(root);
        } 
        // Zig-Zag (Left Right)
        else if (root->left->key < key) {
            cost_counter++;
            root->left->right = splay(root->left->right, key);
            if (root->left->right != nullptr) root->left = leftRotate(root->left);
        }
        return (root->left == nullptr) ? root : rightRotate(root);
    } else {
        cost_counter++;
        if (root->right == nullptr) return root;

        // Zag-Zig (Right Left)
        if (root->right->key > key) {
            cost_counter++;
            root->right->left = splay(root->right->left, key);
            if (root->right->left != nullptr) root->right = rightRotate(root->right);
        } 
        // Zag-Zag (Right Right)
        else if (root->right->key < key) {
            cost_counter++;
            root->right->right = splay(root->right->right, key);
            root = leftRotate(root);
        }
        return (root->right == nullptr) ? root : leftRotate(root);
    }
}

// Inserts a key and splays it to the root
Node* insert(Node* root, int k) {
    if (root == nullptr) return newNode(k);
    root = splay(root, k);
    if (root->key == k) return root;
    Node* newnode = newNode(k);
    if (root->key > k) {
        newnode->right = root;
        newnode->left = root->left;
        root->left = nullptr;
    } else {
        newnode->left = root;
        newnode->right = root->right;
        root->right = nullptr;
    }
    return newnode;
}

// Deletes a node and reorganizes the tree
Node* deleteNode(Node* root, int key) {
    if (!root) return nullptr;
    root = splay(root, key);
    if (key != root->key) return root;
    Node* temp;
    if (!root->left) {
        temp = root;
        root = root->right;
    } else {
        temp = root;
        root = splay(root->left, key);
        root->right = temp->right;
    }
    delete temp;
    return root;
}

// Searches for a node and splays it to the root
Node* search(Node* root, int key) {
    return splay(root, key);
}

// Global variables for Root and GUI Input
Node* root = nullptr;
HWND hInput; 

// Recursive function to print the tree in Console
void printTree(Node* root, int space = 0, int height = 10) {
    if (root == nullptr) return;
    space += height;
    printTree(root->right, space);
    cout << endl;
    for (int i = height; i < space; i++) cout << " ";
    cout << root->key << "\n";
    printTree(root->left, space);
}

// Clears and updates the console display
void UpdateConsole() {
    cout << "\n\n\n"; 
    cout << "========================================\n";
    cout << "      NEW TREE UPDATE (Check Below)     \n";
    cout << "========================================\n";
    
    if(root == nullptr) cout << "Tree is Empty.\n";
    else printTree(root);
    
    cout << "\n----------------------------------------\n";
    cout << "(Use the White Window to control the Tree)\n";
}

// Button Identifiers
#define ID_BTN_INSERT 1
#define ID_BTN_SEARCH 2
#define ID_BTN_DELETE 3
#define ID_BTN_CLEAR  4
#define ID_BTN_ABOUT  5

// Main Window Procedure to handle GUI events
LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp) {
    char buffer[20];
    int val;
    string msgText; 

    switch (msg) {
    case WM_CREATE:
        // Create UI Elements (Labels, Input Box, Buttons)
        CreateWindow("STATIC", "Splay Tree Research Project", WS_VISIBLE | WS_CHILD, 100, 5, 200, 20, hWnd, NULL, NULL, NULL);
        CreateWindow("STATIC", "Enter Number:", WS_VISIBLE | WS_CHILD, 20, 30, 100, 20, hWnd, NULL, NULL, NULL);
        hInput = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 130, 30, 100, 25, hWnd, NULL, NULL, NULL);

        CreateWindow("BUTTON", "INSERT", WS_VISIBLE | WS_CHILD | WS_BORDER, 20, 70, 80, 30, hWnd, (HMENU)ID_BTN_INSERT, NULL, NULL);
        CreateWindow("BUTTON", "SEARCH (Analyze)", WS_VISIBLE | WS_CHILD | WS_BORDER, 120, 70, 150, 30, hWnd, (HMENU)ID_BTN_SEARCH, NULL, NULL);
        CreateWindow("BUTTON", "DELETE", WS_VISIBLE | WS_CHILD | WS_BORDER, 290, 70, 80, 30, hWnd, (HMENU)ID_BTN_DELETE, NULL, NULL);
        CreateWindow("BUTTON", "CLEAR TREE", WS_VISIBLE | WS_CHILD | WS_BORDER, 60, 110, 100, 30, hWnd, (HMENU)ID_BTN_CLEAR, NULL, NULL);
        CreateWindow("BUTTON", "GROUP INFO", WS_VISIBLE | WS_CHILD | WS_BORDER, 180, 110, 100, 30, hWnd, (HMENU)ID_BTN_ABOUT, NULL, NULL);
        CreateWindow("STATIC", "Check Black Console for Visualization!", WS_VISIBLE | WS_CHILD, 20, 160, 300, 20, hWnd, NULL, NULL, NULL);
        break;

    case WM_COMMAND:
        // Handle Button Clicks
        if (LOWORD(wp) == ID_BTN_ABOUT) {
            MessageBox(hWnd, "Group Members:\n1. Nashra Azhar\n2. Minal Sajid\n3. Fizzah Rafiqe\n4. Humna Shehraz\n\nProject: Splay Tree Analysis\nFocus: Temporal Locality Performance", "Group Info", MB_OK | MB_ICONINFORMATION);
        }
        else if (LOWORD(wp) == ID_BTN_CLEAR) {
            root = nullptr;
            UpdateConsole();
            MessageBox(hWnd, "Tree Cleared.", "Reset", MB_OK);
        }
        else {
            GetWindowText(hInput, buffer, 20);
            if(strlen(buffer) == 0) return 0;
            val = atoi(buffer); 

            if (LOWORD(wp) == ID_BTN_INSERT) {
                root = insert(root, val);
                UpdateConsole();
                MessageBox(hWnd, "Inserted & Splayed to Root.", "Success", MB_OK);
            }
            else if (LOWORD(wp) == ID_BTN_SEARCH) {
                cost_counter = 0; 
                root = search(root, val); 
                UpdateConsole();
                
                if(root && root->key == val) {
                    // Display Analysis Report
                    string report = "Number Found!\n\nPerformance Analysis:\n";
                    report += "comparisons (Steps): " + to_string(cost_counter) + "\n";
                    report += "Status: Item moved to ROOT.\n\n";
                    report += "Next access to this item will take Cost = 1 (Proving Temporal Locality).";
                    MessageBox(hWnd, report.c_str(), "Search Analysis", MB_OK | MB_ICONASTERISK);
                }
                else MessageBox(hWnd, "Not Found!", "Error", MB_OK | MB_ICONERROR);
            }
            else if (LOWORD(wp) == ID_BTN_DELETE) {
                root = deleteNode(root, val);
                UpdateConsole();
                MessageBox(hWnd, "Node Deleted.", "Success", MB_OK);
            }
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, msg, wp, lp);
    }
    return 0;
}

int main() {
    cout << "Wait! Loading GUI Window...\n";
    cout << "Project: Splay Tree Analysis\n"; 
    cout << "--------------------------------\n";

    // Register Window Class
    WNDCLASS wc = {0};
    wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "myWindowClass";
    wc.lpfnWndProc = WindowProcedure;

    if (!RegisterClass(&wc)) return -1;

    // Create the Main Window
    CreateWindow("myWindowClass", "Splay Tree Project - Analysis Mode", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 450, 250, NULL, NULL, NULL, NULL);

    // Main Message Loop
    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}