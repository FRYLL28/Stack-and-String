#include <cstring>
struct Node{
    char* data_;
    Node* next = nullptr;
};

struct Stack {
    Node* top = nullptr;
    long long size = 0;
};


void Push(Stack& stack, const char* str){
    Node* new_node = new Node;
    char* data = new char[strlen(str)+1];
    new_node->data_ = strcpy(data,str);
    new_node->next = stack.top;
    stack.top = new_node;
    stack.size += 1;
}

void Pop(Stack& stack){
    if (stack.top != nullptr){
        Node* tmp = stack.top;
        stack.top = stack.top->next;
        delete []tmp->data_;
        delete tmp;
        stack.size-=1;
    }
}

const char* Top(const Stack& stack){
    if (stack.top != nullptr){
        return stack.top->data_;
    }
    return nullptr;
}        

long long Size(const Stack& stack){
    return stack.size;
}

void Clear(Stack& stack){
    while (stack.top != nullptr){
        Node* tmp = stack.top;
        stack.top = stack.top->next;
        delete []tmp->data_;
        delete tmp;
    }
    stack.size = 0;
}