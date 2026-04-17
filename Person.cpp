#include<iostream>
#include<string>
#include"Person.h"
using namespace std;
Person:: Person(): Id(0), name(""), city(""),age(0) {}

Person:: Person(int id,string n,string c,int a):Id(id),name(n),city(c),age(a){}

string Person::getName()const { return name; } //constant function
    int   Person:: getId()   const { return Id; }