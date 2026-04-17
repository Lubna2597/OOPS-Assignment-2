#ifndef PRODUCT_H
#define PRODUCT_H
#include<string>
using namespace std;
class Product{
protected:
int id;
string name;
public:
Product();
Product(string,int);
void setId(int);
void setName(string);
int getId()const;
string getname()const;
virtual void display()const=0;
virtual ~Product(){}
friend class listings;
};
#endif