#include<iostream>
#include"vehicle.h"
using namespace std;
  Vehicle::Vehicle():Product(),categoray(""),city(""),make(""),model(""),bodyType(""),budget(0),mileage(0),fuelConsumption(0){}
    Vehicle::Vehicle(string n,int i,string cate,string c,string ma,string mo,string body,int b,int mil,int fc):Product(n,i),categoray(cate),city(c),make(ma),model(mo),
    bodyType(body),budget(b),mileage(mil),fuelConsumption(fc){
        total++;}
// int Vehicle:: getId()const{return id;}

int Vehicle:: getMilage()const{return mileage;}
int Vehicle:: getFC()const{return fuelConsumption;}
 int Vehicle:: getTotal(){return total;}
int  Vehicle:: getBudget()const{return budget;}
string  Vehicle:: getMake()const{return make;}
string  Vehicle:: getCity()const{return city;}
string  Vehicle:: getBodyType()const{return bodyType;}
string Vehicle::getCate()const{ return categoray; }
void  Vehicle:: updateCity(string newCity){
    city=newCity;
    cout<<"City updated to"<<newCity<<endl;
}
void  Vehicle:: updateBudeget(int newBudget){
    budget=newBudget;
    cout<<"Budget updated. "<<endl;
}
bool  Vehicle:: matchesMake(const string &searchMake) const{
    return make==searchMake;
}
void Vehicle:: showCount(){    //static function: it displays total number of objects created since it is static it only contains static data member
    cout<<"Total vehicles registered: "<<total<<endl;
}
bool operator>(const Vehicle& v1,const Vehicle& v2){
int count1=0;
int count2=0;
if(v1.budget > v2.budget){count2++;}
else if(v1.budget<v2.budget){count1++;}
else{
count1++; count2++;}
if(v1.mileage > v2.mileage){count1++;}
else if(v1.mileage<v2.mileage){count2++;}
else{count1++; count2++;}
if(v1.fuelConsumption > v2.fuelConsumption){count2++;}
else if(v1.fuelConsumption<v2.fuelConsumption){count1++;}
else{count1++; count2++;}
return (count1>count2);

}
bool Vehicle:: operator==(const string &p){
    return make==p;
}
bool Vehicle::operator<=(const int &p)const{
    return budget<=p;
}
bool Vehicle:: operator!=(const string& c)const{
    return city!=c;
}

int Vehicle::total=0;