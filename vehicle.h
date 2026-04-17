//#include<iostream>
#ifndef VEHICLE_H
#define VEHICLE_H
#include"product.h"
//since vehicle is also product available on wbsite so it inherit is
#include<string>
using namespace std;
class Vehicle:public Product{
protected:
string categoray;
string city;
string make;
string bodyType;
string model;
int budget;
int mileage;
int fuelConsumption;
static int total;
public:
Vehicle();
Vehicle(string,int,string,string,string,string,string,int,int, int);

    
static int getTotal();
int getMilage()const;
int getFC()const;
string getCate()const;
int getBudget()const;
string getMake()const;
string getCity()const;
string getBodyType()const;
 //pure virtual function
virtual void display()const=0;

void updateCity(string);
void updateBudeget(int);
bool matchesMake(const string& ) const;
static void showCount();   //static function: it displays total number of objects created since it is static it only contains static data member
friend class listings;
virtual~ Vehicle(){}
friend bool operator>(const Vehicle& v1,const Vehicle& v2); //operator overloading 1
friend class filterItems;
bool operator==(const string&);    //operator overloading 2 it compares string of class
bool operator<=(const int&)const;      //operator overloading 3 
bool operator!=(const string&)const;    //operator overloading 4
};
#endif