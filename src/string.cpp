#include "../string.hpp"

String::String() : data_(new char[1]), size_(0), capacity_(0) {
    data_[0] = '\0';
}

String::String(const char* str) {
    size_t len = strlen(str);
    data_ = new char[len + 1];
    size_ = capacity_ = len;
    memcpy(data_, str, len + 1);
}

String::String(size_t n, char symb) {
    data_ = new char[n + 1];
    size_ = capacity_ = n;
    std::memset(data_, symb, n);
    data_[n] = '\0';
}

String::String(const String& other) {
    data_ = new char[other.capacity_ + 1];
    size_ = other.size_;
    capacity_ = other.capacity_;
    memcpy(data_, other.data_, other.size_ + 1);
}

String::~String() {
    delete[] data_;
}

String& String::operator=(const String& other) {
    if (this == &other) {
        return *this;
    }
    if (other.size_ <= capacity_) {
        size_ = other.size_;
        memcpy(data_, other.data_, other.size_ + 1);
    } 
    else {
        char* new_data = new char[other.capacity_ + 1];
        memcpy(new_data, other.data_, other.size_ + 1);
        delete[] data_;
        data_ = new_data;
        size_ = other.size_;
        capacity_ = other.capacity_;
    }
    return *this;
}

char& String::operator[](size_t index){
    return data_[index];
}
const char& String::operator[](size_t index) const{
    return data_[index];
}

String& String::operator+=(char symb){
    PushBack(symb);
    return *this;
}

String& String::operator+=(const String& other){
    if (size_ + other.size_ > capacity_){
        size_t new_capacity = size_+other.size_;
        char* new_data = new char[new_capacity+1];
        memcpy(new_data,data_,size_);
        memcpy(new_data+size_, other.data_, other.size_);
        delete []data_;
        data_ = new_data;
        capacity_ = size_ = new_capacity;
    }
    else{
        memcpy(data_+size_, other.data_, other.size_);
        size_ += other.size_;
    }
    data_[size_] = '\0';
    return *this;
}
bool operator==(const String& lhs, const String& rhs){
    if (lhs.Size() != rhs.Size()){
        return false;
    }
    return memcmp(lhs.Data(), rhs.Data(), lhs.Size()) == 0;
}
bool operator<(const String& lhs, const String& rhs){
    size_t min_size = lhs.Size() < rhs.Size() ? lhs.Size() : rhs.Size();
    int cmp = memcmp(lhs.Data(), rhs.Data(), min_size);
    if (cmp < 0){
        return true;
    }
    if (cmp > 0){
        return false;
    }
    return lhs.Size() < rhs.Size();
}
bool operator>(const String& lhs, const String& rhs){
    return rhs < lhs;
}
bool operator!=(const String& lhs, const String& rhs){
    return !(lhs == rhs);
}
bool operator>=(const String& lhs, const String& rhs){
    return !(lhs < rhs);
}
bool operator<=(const String& lhs, const String& rhs){
    return !(rhs < lhs);
}
size_t String::Length() const{
    return size_;
}
size_t String::Size() const{
    return size_;
}
size_t String::Capacity() const{
    return capacity_;
}

void String::PushBack(char symb){
    if (size_ == capacity_){
        size_t new_capacity = (capacity_+1)*2;
        char* new_data = new char[new_capacity+1];
        memcpy(new_data,data_,size_);
        delete []data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }
    data_[size_] = symb;
    size_+=1;
    data_[size_] = '\0';
}

void String::PopBack(){
    if (size_ > 0){
        data_[size_-1] = '\0';
        size_ -= 1;
    }
}

void String::ShrinkToFit(){
    if (capacity_ > size_){
        char* new_data = new char[size_+1];
        memcpy(new_data, data_, size_+1);
        delete []data_;
        data_ = new_data;
        capacity_ = size_;
    }
}

String String::Substr(size_t start, size_t count) const{
    if (start >= size_){
        start = size_;
        count = 0;
    }
    if (count > size_ - start){
        count = size_ - start;
    }
    String substr(count,'x');
    memcpy(substr.data_, data_+start, count);
    return substr;
}

size_t String::Find(const String& substr) const{
    if (substr.size_ > size_){
        return Length();
    }
    for (size_t i = 0; i < size_ - substr.size_ +1; i++){
        int cmp = memcmp(data_+i, substr.data_, substr.size_);
        if (cmp == 0){
            return i;
        }
    }
    return Length();
}

size_t String::Rfind(const String& substr) const{
    if (substr.size_ > size_){
        return Length();
    }
    for (size_t i = size_-substr.size_+1; i > 0; i--){
        int cmp = memcmp(data_+i-1, substr.data_, substr.size_);
        if (cmp == 0){
            return i - 1;
        }
    }
    return Length();
}

char& String::Front(){
    return data_[0];
}
const char& String::Front() const{
    return data_[0];
}
char& String::Back(){
    return data_[size_-1];
}
const char& String::Back() const{
    return data_[size_-1];
}

bool String::Empty() const{
    return size_ == 0;
}

char* String::Data(){
    return data_;
}
const char* String::Data() const{
    return data_;
}

void String::Clear(){
    size_ = 0;
    data_[0] = '\0';
}


String operator+(const String& lhs, const String& rhs){
    String result(lhs);
    result+=rhs;
    return result;
}
String operator+(char lhs, const String& rhs){
    String result(1,lhs);
    result+=rhs;
    return result;
}
String operator+(const String& lhs, char rhs){
    String result(lhs);
    result+=rhs;
    return result;
}

std::ostream& operator<<(std::ostream& out, const String& str){
    out.write(str.Data(),str.Length());
    return out;
}

std::istream& operator>>(std::istream& in, String& str){
    str.Clear();
    char c;
    bool started = false;
    while (in.get(c)){
        if (c == ' ' || c == '\n' || c == '\t' || c == '\r'){
            if (!started){
                continue;
            }
            break;
        }
        started = true;
        str.PushBack(c);
    }
    if (started && in.fail()){
        in.clear(std::ios::eofbit);
    }
    return in;
}