#include<iostream>
#include<stack>


using namespace std; 

struct Node {
    int val;
    Node * left;
    Node * right;
    Node(int val):val(val), left(nullptr), right(nullptr) {};
    Node(int val, Node* left, Node * right) : val(val), left(left), right(right) {};
};

Node * insert(Node *root, int value) {
    Node * prev = nullptr;
    Node * actualRoot = root;

    while(root) {
        if(value < root->val) {
            prev = root;
            root = root->left;
        } else {
            prev = root;
            root = root->right;
        }
    }
    // head empty 
    if (prev == nullptr) 
        return new Node(value);
    if (value < prev->val)
        prev->left = new Node(value);
    else 
        prev->right = new Node(value);
    return actualRoot;
}

void inorder(Node * root) {
    if (root == nullptr)
        return;
    inorder(root->left);
    cout << root->val << " ";
    inorder(root->right);
}

void iterative_inorder(Node * root) {
    stack<Node *> s;
    Node * curr = nullptr;
    curr = root;
    Node * node = nullptr;  

    while (!s.empty() || curr != nullptr) {
        while(curr != nullptr) {
            s.push(curr);
            curr = curr->left;
        }
        node = s.top();
        s.pop();
        cout << node->val << " ";
        if(node->right)
            curr = node->right;
    }
}

void iterative_preorder(Node * root) {

    stack<Node *> s;
    Node * curr = nullptr;
    Node * top = nullptr;
    curr = root;

    while(!s.empty() || curr != nullptr) {
        while(curr){
            cout << curr->val << " ";
            if(curr->right)
                s.push(curr->right);
            curr = curr->left;
        }

        if(s.empty()) 
            continue;
        top = s.top();
        s.pop();
        curr = top;
    }

}

void iterative_postorder(Node * root) {
    Node* curr = nullptr;
    stack<Node *> s;
    curr = root;
    Node* node = nullptr;
    Node* top = nullptr;

    while( !s.empty() || curr ) {
        while(curr) {
            if(curr->right)
                s.push(curr->right);
            s.push(curr);
            curr = curr->left;
        }

        if(s.empty())
            continue;
        
        curr = s.top();
        s.pop();
        if( !s.empty()  && curr->right == s.top()) {
            node = s.top();
            s.pop();
            s.push(curr);
            curr = node;
        } else {
            cout << curr->val << " ";
            curr = nullptr;
        }

    }

}

int main() {
    Node * root = nullptr;
    root = insert(root, 20);
    root = insert(root, 10);
    root = insert(root, 30);
    root = insert(root, 35);
    root = insert(root, 35);
    

    cout << "inorder : ";
    inorder(root);
    cout << endl; 

    cout << "iterative inorder : ";
    iterative_inorder(root);
    cout << endl; 

    cout << "iterative preorder : ";
    iterative_preorder(root);
    cout << endl; 

    cout << "iterative postorder : ";
    iterative_postorder(root);
    cout << endl; 

}