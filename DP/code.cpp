#include<iostream>
using namespace std;

int fibonacci(int n){ // Normal Code with (2^n) time complexity
    if( n == 0 || n == 1){
        return n;
    }
    return fibonacci(n-1) + fibonacci (n-2);
}

int main(){
    int n = 5;

}