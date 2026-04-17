#include<iostream>
#include"product.h"
using namespace std;
Product::Product(){}

Product:: Product(string n ,int i):name(n),id(i){}
void Product::setName(string n){
    name=n;
}
void Product::setId(int i){
    id=i;
}
int Product::getId()const{
    return id;
}
string Product::getname()const{
    return name;
}



