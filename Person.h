#ifndef PERSON_H
#define PERSON_H
#include<string>
using namespace std;
class Person{
    protected:
const int Id; //constant data member: 1
const string name;  //constant data member: 2
const string city;  //constant data member: 3
const int age;  
public:
Person();
Person(int ,string,string,int );
string getName() const; //constant function
int getId()const;
virtual void display()const=0;
virtual ~Person(){}
};
#endif