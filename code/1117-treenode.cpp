#include<iostream>
#include<cassert>
using namespace std;
struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v):val(v),left(nullptr),right(nullptr){}
};
template<typename T>
class Stack{
    T data[100];
     int top;
    public:
    Stack():top(0){}
    void push(T v){
        assert(top<100);
        data[top++]=v;
    }
    void pop(){
        if(empty())return;
        top--;
    }
    T peek()const{
        assert(!empty());
        return data[top-1];
    }
    bool empty()const{
        return top==0;
    }
    int size()const{
        return top;
    }

};

void inorderIterative(TreeNode* root){
        Stack<TreeNode*>st;
        TreeNode* curr=root;
        while(curr!=nullptr||!st.empty()){
            while(curr!=nullptr){
                st.push(curr);
            curr=curr->left;
            }
            curr=st.peek();
            st.pop();
            cout<<curr->val<<" ";
            curr=curr->right;
        }
        cout<<endl;
    }

void preorderIterative(TreeNode* root) {
    Stack<TreeNode*> st;
    if (root != nullptr) st.push(root);
    while (!st.empty()) {
        TreeNode* p = st.peek();
        st.pop();
        cout << p->val << " ";          // 一弹就打印（根）
        if (p->right != nullptr) st.push(p->right);   // 先压右
        if (p->left  != nullptr) st.push(p->left);    // 后压左 → 左先出
    }
    cout<<endl;
}

void postorderIterative(TreeNode* root){
    Stack<TreeNode*> s1,s2;
    if (root != nullptr) s1.push(root);
    while (!s1.empty()) {
        TreeNode* p = s1.peek();
        s1.pop();
        s2.push(p);        
        if (p->left  != nullptr) s1.push(p->left);   
        if (p->right != nullptr) s1.push(p->right);   
        
    }
    while(!s2.empty()){
        TreeNode* p=s2.peek();
        s2.pop();
        cout<<p->val<<" ";
    }
    cout<<endl;
}

int main(){
    TreeNode v(4);                     // 对象（栈上）
v.left  = new TreeNode(2);         // 对象用 . 取成员
v.right = new TreeNode(6);
v.left->left  = new TreeNode(1);   // 指针用 ->
v.left->right = new TreeNode(3);
v.right->left = new TreeNode(5);
inorderIterative(&v);              // 传地址
preorderIterative(&v);
postorderIterative(&v);
}