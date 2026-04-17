#include<iostream>
#include<string>
#include"Person.h"
#include"product.h"
#include"vehicle.h"

using namespace std;

class WebsiteFeatures{ //It is parent class for almost all available features of website
protected:
string name;
public:
WebsiteFeatures(string n):name(n){};
};
class filterItems;
class cart;

                                    //1-Autoparts
class Autoparts:public Product{  //Autopart is product of available on website thats why it inherits it
int price;
string brand;
string Features;
bool IsAvailable;
bool freeShipping;

static int total;
struct CartEntry{
    int Id;
    int price;
    int  quantity;
};
CartEntry cartArray[50];
int cartCount;
 int num;
 static Autoparts *allParts[100];
public:

Autoparts():Product(),price(0),brand(""),Features(""),IsAvailable(false),freeShipping(false),cartCount(0){}
Autoparts(int ID,string n,int p,string b,string f):Product(n,ID),price(p),brand(b),Features(f),IsAvailable(true),freeShipping(true),cartCount(0){
    allParts[total]=this;
    total++;
}
int getPrice()const{
    return price;
}
string getBrand()const{
    return brand;
}
bool getShipping()const{
    return freeShipping;
}

static int getTotal(){
    return total;
}
void setPrice(int p) { 
    price = p; }
void setAvailable(bool a) { 
    IsAvailable = a; }
// void display()const{

//     cout<<"ID: "<<id<<endl;
//     cout<<"Name: "<<name<<endl;
//     cout<<"Price: "<<price<<endl;
//     cout<<"Brand: "<<brand<<endl;
//     cout<<"Features: "<<Features<<endl;
//     cout<<"Available: "<<IsAvailable<<endl;
//     cout<<"Free Shipping"<<freeShipping<<endl;
//     cout<<"-----------------------------"<<endl;
// }

void AddToCart(){
 cout<<"How many items you want to put in Cart: ";
 cin>>num;
if(cartCount+num>50){
    cout<<"Cart full !"<<endl;
    return;
}
 for(int i=0;i<num;i++){
    cout<<"Enter id:";
    cin>>cartArray[cartCount].Id;
    for(int j=0;j<total;j++){
        if(allParts[j]&&allParts[j]->id==cartArray[cartCount].Id){
cartArray[cartCount].price=allParts[j]->price;
        }
    }
    cout<<"Enter quantity: ";
    cin>>cartArray[cartCount].quantity;
    cartCount++;
 }   
}

void AddToCart(int itemId, int quantity) {   // overloaded version
    if(cartCount >= 50){ 
        cout<<"Cart full!"<<endl; 
        return; 
    }
    cartArray[cartCount].Id = itemId;
    cartArray[cartCount].quantity = quantity;
    for(int j=0;j<total;j++){
        if(allParts[j] && allParts[j]->id == itemId){
            cartArray[cartCount].price = allParts[j]->price;
        }
    }
    cartCount++;
    cout<<"Item added to cart"<<endl;
}


void removeFromCart(int partID){
    for(int i=0;i<cartCount;i++){
        if(cartArray[i].Id==partID){
for(int j=i;j<cartCount-1;j++){
    cartArray[j]=cartArray[j+1];
}
    cartCount--;
    cout<<"Item removed from Cart"<<endl;
    return;}}}
void updateFeatures(string newFeatures){
    Features=newFeatures;
    cout<<"Features updated."<<endl;}
static void showAllParts(){
    cout<<"====All Parts==="<<endl;
    for(int i=0;i<total;i++){
        if(allParts[i])allParts[i]->display();
    }
}

static void showCount(){    //static function: it displays total number of objects created since it is static it only contains static data member
    cout<<"Total AutoParts registered: "<<total<<endl;
}

void display()const{

    cout<<"ID: "<<id<<endl;
    cout<<"Name: "<<name<<endl;
    cout<<"Price: "<<price<<endl;
    cout<<"Brand: "<<brand<<endl;
    cout<<"Features: "<<Features<<endl;
    cout<<"Available: "<<IsAvailable<<endl;
    cout<<"Free Shipping"<<freeShipping<<endl;
    cout<<"-----------------------------"<<endl;
}
friend class Buyer; //Becasue buyer can add product to cart
friend class cart; //because cart can access its private member so that it can perform its function easily
friend class listings;  //when user sees the products through listings so listings is like moderator for it
friend class filterItems; // the class filter on the basis of data members and if not friend class then member would have been public which would have exposed them to everyone
};
int Autoparts::total=0; //static data initilized
Autoparts*Autoparts::allParts[100]={nullptr};

                                    //2-Cart
class cart:public WebsiteFeatures{ //Since cart is feature so it inherits websiteFeatures
int beforeDiscount;
int total;
bool discount=false;

int partCount;
int PromoCode;

const int CartID; //constant data member 5
public:
cart():WebsiteFeatures(""),beforeDiscount(0),total(0),PromoCode(0),CartID(0),discount(false),partCount(0){}

cart(string n,int t,int id,int code=123):beforeDiscount(0),total(t),CartID(id),PromoCode(code),discount(false),partCount(0),WebsiteFeatures(n){}

int getTotalAmount()const{   //constant function
    return total;
}
int getCardId()const{ //constant function
    return CartID;
}
bool hasDiscount()const{ //constant function
    return discount;
}
void setPromoCode(int code){ //constant function
    PromoCode=code;
}
bool verifyPromo(){   //constant function
    int promo;
    cout<<"Enter Promo code:";
    cin>>promo;
    if(PromoCode==promo){
        return true;
    }
    else{
        return false;
    }

}
void setPartcount(int n){
    partCount=n;
}
void calculateTotal(Autoparts *aut){
    int sum=0;
for(int i=0;i<partCount;i++){
    for(int j=0;j<aut[i].cartCount;j++)
    sum+=((aut[i].cartArray[j].price)* aut[i].cartArray[j].quantity);
    beforeDiscount=sum;
}
string input;
cout<<"Do you have a promocode?";
cin>>input;

if(input=="YES"||input=="yes"||input=="yes"){
if(verifyPromo()){
    total=sum*0.80;
    discount=true;
cout<<"Promo applied! 20% off"<<endl;
}
else{
    cout<<"Invalid Promo code"<<endl;
    total=beforeDiscount;
}
}
else{
    total=beforeDiscount;
}
}

void showBill(Autoparts *aut)const{   //constant function

 cout<<"=============Cart Items============"<<endl;
   for(int i=0;i<partCount;i++){
    for(int j=0;j<aut[i].cartCount;j++){
        cout<<"Part ID:"<<aut[i].cartArray[j].Id<<" | Qty :"<<aut[i].cartArray[j].quantity<<endl;

    }
   }
    cout<<"=======Total Bill:======="<<endl;
    if(discount){
        cout<<"Total Price before discount: "<<beforeDiscount<<endl;
        cout<<"Total Price after discount: "<<total<<endl;
        cout<<"You saved: "<<beforeDiscount-total<<endl;
    }
    else{
        cout<<"Total Price: "<<total<<endl;
    }
}
void viewCart(Autoparts *aut) const{    //constant function
        cout<<"========================="<<endl;
for(int i=0;i<partCount;i++){
    for(int j=0;j<aut[i].cartCount;j++){
        cout<<"Id: "<<aut[i].cartArray[j].Id<<" Qty: "<<aut[i].cartArray[j].quantity<<"Price: "<<aut[i].cartArray[j].price<<endl;
    }
}
}

 void removeItem(int partId,Autoparts *aut){

  for(int i=0;i<partCount;i++){
aut[i].removeFromCart(partId);
    }
  }  
 
//}


};
                                    //3-Cars
class Cars:public Vehicle{
    static int count;
public:
Cars(){
    count++;
}
Cars(string n,int i,string cate,string c,string ma,string mo,string body,int b,int mi,int fc):Vehicle(n,i,cate,c,ma,mo,body,b,mi,fc){
    count++;
}
void display()const override{ // void display is overriding base class vehicle function  so that it can add functionality according to this class
cout<<"=====Car Details===="<<endl;
cout<<"Category: "<<categoray<<endl;
cout<<"City: "<<city<<endl;
cout<<"Body Type: "<<bodyType<<endl;
cout<<"Model: "<<model<<endl;
cout<<"Budget: "<<budget<<endl;
}
friend class listings; //so that listing can easily manage it
};
int Cars::count=0;
                                    //4-Bike
class Bikes:public Vehicle{
    static int bikeCount;
    public:
    Bikes(){bikeCount++;}
    Bikes(string n,int i,string cate,string c,string ma,string mo,string body,int b,int mi,int fc):Vehicle(n,i,cate,c,ma,mo,body,b,mi,fc){bikeCount++;}
    
void display()const override{
cout<<"=====Bike Details===="<<endl;
cout<<"Category: "<<categoray<<endl;
cout<<"City: "<<city<<endl;
cout<<"Body Type: "<<bodyType<<endl;
cout<<"Model: "<<model<<endl;
cout<<"Budget: "<<budget<<endl;
}
friend class listings; //so that listing can easily manage it
};
int Bikes::bikeCount=0;


                                    //5-listings
class listings{
Vehicle **vehicles;
int numVehicles;
int maxVehicles;
Autoparts *autoparts;
int numAuto;
int maxAuto;
bool isActive;
string listingOwner;
bool forVehicles;
bool forAuto;
public:
//Default
listings():vehicles(nullptr),numVehicles(0),maxVehicles(0),autoparts(nullptr),numAuto(0),maxAuto(0),isActive(true),listingOwner(""){}

//for vehicles
listings(int maxV,string owner,bool forV=true,bool forA=false):vehicles(nullptr),numVehicles(0),maxVehicles(0),autoparts(nullptr),numAuto(0),maxAuto(0),isActive(true),listingOwner(owner),forVehicles(forV),forAuto(forA){
    if(forVehicles)
 {   vehicles=new Vehicle*[maxV];
    autoparts=nullptr;
    maxVehicles=maxV;
}
    else{
   autoparts=new Autoparts[maxV];
    vehicles=nullptr;
    maxAuto=maxV;

    }
}
listings(const listings&other):vehicles(nullptr),numVehicles(other.numVehicles),maxVehicles(other.maxVehicles),numAuto(other.numAuto),maxAuto(other.maxAuto),isActive(other.isActive),listingOwner(other.listingOwner){
    vehicles=nullptr;
    autoparts=nullptr;
    if(other.vehicles&& maxVehicles>0){
        vehicles=new Vehicle*[maxVehicles];
        for(int i=0;i<numVehicles;i++){
            vehicles[i]=other.vehicles[i];
        }}
        if(other.autoparts&&maxAuto>0){
            autoparts=new Autoparts[maxAuto];
            for(int i=0;i<numAuto;i++){
                autoparts[i]=other.autoparts[i];
            }
        }
    
}
//operator overloading 5
// if any alreading member is assigned then for proper assigning with deep copy this is necessary
listings &operator=(const listings& li){    
    if(this!=&li){
       if(forVehicles){
for(int i=0;i<numVehicles;i++){
    delete vehicles[i];
    vehicles[i]=nullptr;
}
delete[]vehicles;
vehicles=nullptr;
       }
    if(forAuto){
        delete[] autoparts;
        autoparts=nullptr;
    }
        numVehicles = li.numVehicles;
        maxVehicles = li.maxVehicles;
        numAuto = li.numAuto;
        maxAuto = li.maxAuto;
        isActive = li.isActive;
        listingOwner = li.listingOwner;
        forAuto=li.forAuto;
        forVehicles=li.forVehicles;

     if(li.vehicles && maxVehicles > 0) {
            vehicles = new Vehicle*[maxVehicles];       
            for(int i = 0; i < numVehicles; i++) {
                vehicles[i] = li.vehicles[i];        
            }
            for(int i = numVehicles; i < maxVehicles; i++) {
                vehicles[i] = nullptr;                  
            }
        }


              if(li.autoparts && maxAuto > 0) {
            autoparts = new Autoparts[maxAuto];         
            for(int i = 0; i < numAuto; i++) {
                autoparts[i] = li.autoparts[i];      
            }
        }
    }
    return *this;



}

// this operator is decrement and decreases value by 1
listings &operator--(){
    if(numAuto>0)
   { numAuto--;}
   else{
    cout<<"Nothing to remove"<<endl;
   }
    return *this;
}


int getNumV()const{
    return numVehicles;
}
int getAuto()const{
    return numAuto;
}
bool getActive()const{return isActive;}

void setActive(bool a){
    isActive=a;
}
void setOwner(string o){
    listingOwner=o;
}
//Add vehicles
void AddVList(Vehicle *newV)
{
    if(vehicles && numVehicles<maxVehicles){
vehicles[numVehicles++]=newV;
cout<<"Vehicle added"<<endl;
    }
    
// else{
//     cout<<"Limit ends"<<endl;
// }

}
void AddAList(Autoparts *newA)
{
    if(autoparts&& maxAuto>numAuto){
autoparts[numAuto++]=*newA;
cout<<"AutoPart Added"<<endl;
    }
// else{
//     cout<<"Limit ends"<<endl;
// }
}

void displayV()const
{
    for(int i=0;i<numVehicles;i++){
        vehicles[i]->display();
    }
}
void displayA()const
{
    for(int i=0;i<numAuto;i++){
        autoparts[i].display();
    }
}

void deleteVehicle(int did){

bool found =false;
for(int i=0;i<numVehicles;i++){
    if(vehicles[i]->id==did){
    for(int j=i;j<numVehicles-1;j++){
        vehicles[j]=vehicles[j+1];}
        numVehicles--;
        found=true;
        cout<<"Vehicle deleted"<<endl;
        break;
    }
}

if(!found){
cout<<"Incorrect Id"<<endl;

}
}
void deleteAuto(int did){
bool found=false;


for(int i=0;i<numAuto;i++){
    if(autoparts[i].id==did){
       for(int j=i;j<numAuto-1;j++){
        autoparts[j]=autoparts[j+1];}
        this->numAuto--;  // operator overloading being used here
        found=true;
        cout<<"Autopart deleted"<<endl;
        break;
    
       }
}
if(!found){
cout<<"Incorrect Id"<<endl;
}

}
void searchByMake(const string &make)const{
    bool found=false;
    for(int i =0;i<numVehicles;i++){
        if(vehicles[i]->matchesMake(make)){
            vehicles[i]->display();
            found=true;
        }
    }
    if(!found){
        cout<<"No vehicles foundfor make: "<<make<<endl;
    }
}
~listings(){
   
    delete[] vehicles;
    delete[] autoparts;
}
};

                                    //6-Review
class Review:public WebsiteFeatures{
int comfort;
int  fuelEconomy; 
int performance;
int ValueForMoney;
string comment;
float overall=0; 
int prodId;
public:
Review():comfort(0),fuelEconomy(0),performance(0),ValueForMoney(0),comment(""),overall(0.0),WebsiteFeatures(""){}
Review(int com,int fe,int p,int vm,string c,string n):comfort(com),fuelEconomy(fe),performance(p),ValueForMoney(vm),comment(c),overall(0.0),WebsiteFeatures(n){}
Review(const Review&other):comfort(other.comfort),fuelEconomy(other.fuelEconomy),performance(other.performance),ValueForMoney(other.ValueForMoney),comment(other.comment),overall(other.overall),WebsiteFeatures(other.name){}

// cin and cout are overloaded so that they can easily take input and display output of the class and istream and ostream are always used as friend because stream object on the left-hand side of the operator and the user-defined object is on the right, the operator cannot be a member function of the user-defined class
friend istream &operator>>(istream &in,Review& r1);
friend ostream&operator<<(ostream& out, Review&r1);
float getOverall()const{
    return overall;}
string getComment()const{
    return comment;}
void SetComment(string c){
    comment=c;}
void rate(){
    cin>>*this; //cin operator being applied
    overall=calTotal();
    }
void review(){
    cout<<"Write Review:"<<endl;
cin.ignore();
getline(cin,comment);}
float calTotal()const{
    return(((comfort+fuelEconomy+performance+ValueForMoney))/4);
    }
void display(){
 cout<<*this;} //cout operator being applied here
void resetReview(){
    comfort=fuelEconomy=performance=ValueForMoney=0;
    overall=0.0;
    comment="";
    cout<<"Review reset"<<endl;
    
}

};
istream &operator>>(istream &in,Review &r1){   //operator overloading 6
        cout<<"Write product Id number: ";
    in>>r1.prodId;
    cout<<"=========Mark on the scale of 5======"<<endl;
    cout<<"Performance: ";
    in>>r1.performance;
    cout<<"comfort:";
    in>>r1.comfort;
    cout<<"Fuel Economy: ";
    in>>r1.fuelEconomy;
    cout<<"Value for Money: ";
    in>>r1.ValueForMoney;
    return in;
}
ostream &operator<<(ostream &out, Review& r1){   //operator overloading 7
    out<<"===REVIEW DISPLAY==="<<endl;
    out<<"Product code: "<<r1.prodId<<endl;
    out<<"Performance: ";
    out<<r1.performance;
    out<<"comfort:";
    out<<r1.comfort;
    out<<"Fuel Economy: ";
   out<<r1.fuelEconomy;
    out<<"Value for Money: ";
    out<<r1.ValueForMoney;
    out<<"Overall: ";
    out<<r1.calTotal()<<endl;
    return out;
}
                                    //7-Forum
class Forum:public WebsiteFeatures{ //sinc forum is one of the features of website
    string topicName;
   static int numTopic;
   int topicId;
    string message;
    //int numMessage=0;
    string category;
    string reply[100];
    int numReply=0;
    int numViews=0;
    public:
     Forum():topicName(""),message(""),category(""),numReply(0),numViews(0),WebsiteFeatures(""){
    numTopic++;
    topicId=numTopic;}
    Forum(string topic,string m,string ca,string n):topicName(topic),category(ca),message(m),numReply(0),numViews(0),WebsiteFeatures(n){
numTopic++;
topicId=numTopic;}
    void setTopic(string s){
        topicName=s;}
string getTopicName(){
    return topicName;}
int getTopicId(){
    return topicId;}
    static int getNumTopic(){
        return numTopic;}
    void setCategoray(string c){
        category=c;}
        void WriteMessage(){
        cout<<"Share your thoughts or queries with community: "<<endl;
       cin.ignore();
       getline(cin,message);}
    void WriteReply(string r){
        if(numReply<100)
{reply[numReply++]=r;}
else{
    cout<<"Reply limit reached."<<endl;}
    }

//operator overloading 8
//this overloading increases number of views

    Forum &operator++(){ 
        this->numViews++;
return *this;
    }
    void incrementViews(){
        this->numViews++;
    }
    void display()const{
        cout<<"========Topic # "<<topicId<<"============"<<endl;
        cout<<"========Topic Name: "<<topicName<<"============"<<endl;
        cout<<"Category: "<<category<<endl;
        cout<<message<<endl;
        cout<<"--------------------------------------------------------"<<endl;
        cout<<"Replies: "<<endl;
        for(int i=0;i<numReply;i++){
            cout<<i+1<<": "<<reply[i]<<endl;
        }
        cout<<"Number of Views: "<<numViews<<endl;
    }


};
int Forum::numTopic=0;
                                    //8-Admin
class Admin:public Person{ // As admin is a person

// aggregation because if admin destroys both list and forum not necesarily destry they have weak relation
listings *list;  
Forum *forum;
Vehicle *vehicles;
public:
Admin() : Person(),
              list(nullptr), forum(nullptr) {}

Admin(int id,string n,string c,listings *l,Forum *f,int a):Person(id,n,c,a),list(l),forum(f){}

// Admin(const Admin& other)
//         : Id(other.Id), name(other.name), city(other.city), list(other.list), forum(other.forum),age(other.age) {}

void removeListings(){
    int input;
    cout<<"Write 1 if you want to remove vehicle and 0 if autoparts"<<endl;
    cin>>input;
    int id;
    cout<<"Enter the id to delete: ";
    cin>>id;
    if(input==1)
{list->deleteVehicle(id);}
else{
    list->deleteAuto(id);
}
}
void removeForum(Forum forums[],int count){
    int input;
    cin>>input;
    cout<<"Write discussion id: "<<endl;
    bool found =false;
    for(int i=0;i<count;i++){
if(forums[i].getTopicId()==input){
    for(int j=i;j<count-1;j++){
    forums[j]=forums[j+1];}
    cout<<"Forum post removed."<<endl;
    found=true;
    break;}
    
}
    
}
void approveListing(){
    list->setActive(true);
    cout<<"Listing approved by Admin: "<<name<<endl;
}
void display()const{
    cout<<"=====Display Admin Details====="<<endl;
    cout<<"Name: "<<name<<endl;
    cout<<"ID: "<<Id<<endl;
    cout<<"City: "<<city<<endl;
    cout<<"Age: "<<age<<endl;
}


};
                                      //class 9 Seller
class Seller:public Person{ // As Seller is a person
    

listings *l;
Forum *forum;

public:
struct Advert{
    string message;
   static int num;
    string productName;
    int price;
    string color;
};
Advert adverts[10];
int advertCount;
Seller():Person(),l(nullptr),forum(nullptr),advertCount(0){}

Seller(string n,int ID,int a,string c,listings *li, Forum * f):Person(ID,n,c,a),l(li),forum(f),advertCount(0)
{}

void addVehicles(Vehicle *v){    
    
    l->AddVList(v);
}
void addAuto(Autoparts *a){
    l->AddAList(a);
}
void PostonForum(){
    string topic;
    cout<<"Enter topic name: ";
    cin.ignore();

    getline(cin,topic);
    forum->setTopic(topic);
    forum->WriteMessage();
}
void addReply(){
    cout<<"Enter post ID to reply: "<<endl;
    int postId;
    cin>>postId;

    if (forum->getTopicId()==postId)
    {
    cout<<"Write Reply: "<<endl;
    string reply;
    cin>>reply;
    forum->WriteReply(reply);}
    else{
        cout<<"Post not found"<<endl;
    }
}


void addReply(int postId){//overloaded function  becuase in previous no parameter was there and here it has paramter and user can directly pass it there won't b any separate cin or variable declared

    if (forum->getTopicId()==postId)
    {
    cout<<"Write Reply: "<<endl;
    string reply;
    cin>>reply;
    forum->WriteReply(reply);}
    else{
        cout<<"Post not found"<<endl;
    }
}

//operator overloading 9
//it overloads a bool to make sure advert count is not greater than 10
bool operator>=(int p){ 
return advertCount>=p;
}

 void postAdd(){
    cout<<"======You are Posting add"<<endl;
    if(this->advertCount>=10){
        cout<<"Advert limit reached"<<endl;return;
    }
    cout<<"Enter Product Name: ";
    cin.ignore();
    getline(cin,adverts[advertCount].productName);
    cout<<"Enter color: ";
    getline(cin,adverts[advertCount].color);
    cout<<"Enter Price:" ;
    cin>>adverts[advertCount].price;
    cout<<"Other details: ";
    cin.ignore();
    getline(cin,adverts[advertCount].message);
    advertCount++;
    Advert::num++;
    cout<<"Advert posted"<<endl;}

void displayAdverts()const{        //constant function
    cout<<"===ADVERTISEMENT==="<<endl;
    for(int i=0;i<advertCount;i++){
        cout<<"Product: "<<adverts[i].productName<<endl;
        cout<<"Color: "<<adverts[i].color;
        cout<<"Price: "<<adverts[i].price<<endl;
    }
}
void display()const{ // override from person class
    cout<<"=====Display Seller Details====="<<endl;
    cout<<"Name: "<<name<<endl;
    cout<<"ID: "<<Id<<endl;
    cout<<"Age: "<<age<<endl;
    cout<<"City: "<<city<<endl;
}
};
int Seller::Advert::num=0;

                                    //class 10 Buyer
class Buyer:public Person{   //because biyer is person
string address;
long contact;
listings favourites; //composition because if buyer is destroyed its list of favourites will also be destroyed
int buyerId;
Forum *forum;// aggrgation
Review review;  //composition because if buyer is destroyed its review  will also be destroyed
Autoparts aut;
cart c1;       //composition because if buyer is destroyed its cart will also be destroyed
public:
Buyer():address(""),contact(0),buyerId(0),forum(nullptr),Person(){}

Buyer(int id,string n,string c,int ag, string a, long num,Forum *f,int bid):address(a),contact(num),buyerId(bid),favourites(20,n,true),forum(f),Person(id,n,c,ag){}

Buyer(const Buyer&other):Person(other),address(other.address),contact(other.contact),buyerId(other.buyerId),favourites(other.favourites),forum(other.forum){}
string getName()const{    //constant function
    return name;
}
int getId()const{return buyerId;}  //constant function

void SendMessage(Seller *s){
    cout<<"===== Message to "<<s->getName()<<" ===="<<endl;
    string message;
cin.ignore();
getline(cin,message);
cout<<"Message sent: \"" <<message<<"\""<<endl;
}
void addVToFavourites(Vehicle *v){
favourites.AddVList(v);
cout<<"Vehicles added to favourites"<<endl;
}
void addAToFavourites(Autoparts *v){
favourites.AddAList(v);
cout<<"Autoparts added to favourites"<<endl;
}
void viewFavourites()const{   //constant function
    cout<<"===Your Favourites==="<<endl;
    favourites.displayV();
    favourites.displayA();
}

void PostonForum(){
    cout<<"===Welcome to PakWheel discussion forum==="<<endl;
    string topic;
    cout<<"Enter topic name: ";
  cin.ignore();
  getline(cin,topic);
    forum->setTopic(topic);
    forum->WriteMessage();
}
void addReply(){
    cout<<"Post Id to repy to: "<<endl;
    int postId;
    cin>>postId;
    if (forum->getTopicId()==postId)
    {
    cout<<"Write Reply: ";
   cin.ignore();
   string reply;
   getline(cin,reply);
    forum->WriteReply(reply);}
}
void addReply(int postId){ //overloaded  with this user can directly pass id unlike previous with noparameter

    if (forum->getTopicId()==postId)
    {
    cout<<"Write Reply: ";
   cin.ignore();
   string reply;
   getline(cin,reply);
    forum->WriteReply(reply);}
}
void showDetails()const{   //constant function
    cout<<"Buyer: "<<name<<" | ID: "<<buyerId<<endl;
}
void giveReview(){
review.rate();
review.getOverall();
review.review();
review.calTotal();
review.display();
}
void addToCart(){
    aut.AddToCart();
    c1.setPromoCode(123);
   c1.setPartcount(aut.num);
    c1.viewCart(&aut);
    c1.calculateTotal(&aut);
    c1.showBill(&aut);
}
void viewAdd(Seller *s){
    s->displayAdverts();
}

void display()const{
    cout<<"=====Display Buyer Details====="<<endl;
    cout<<"Name: "<<name<<endl;
    cout<<"ID: "<<Id<<endl;
    cout<<"Age: "<<age<<endl;
    cout<<"City: "<<city<<endl;
}

};
                            //11-Filters

class filterItems:public WebsiteFeatures{ //filtering product is feature of website
long price;
string make;
string city;
bool freeShipping;
string brand;
string bodyType;
public:
filterItems() : price(0), make(""), city(""),
                    freeShipping(false), brand(""), bodyType(""),WebsiteFeatures(""){}
filterItems(long p,string m,string c,string b,string bt,string n):price(p),make(m),city(c),freeShipping(true),brand(b),bodyType(bt),WebsiteFeatures(n){
}
void setPriceLimit(long p)  { 
    price = p;
 }
    void setMake(string m)     
    { make = m; }
    void setCity(string c) {
         city = c; }
    void setBrand(string b){ 
        brand = b; }
void filterByPriceV(Vehicle** const li,int count)const{  //constant function and constant pointer
    cout<<"====Vehicles under Budget "<<price<<"==="<<endl;
for(int i=0;i<count;i++){
    if(*li[i]<=price){ // operator overloading being applied here
        li[i]->display();
    }
}
}
void filterByMakeV(Vehicle **const li,int count)const{  //constant function and constant pointer
    cout<<"===Filter by Make==="<<endl;
for(int i=0;i<count;i++){
    if(*li[i]==make){ // operator overloading being applied here
        li[i]->display();
    }
}
}

void filterByCityV(Vehicle**const li,int count){       //constant function and constant pointer
    cout<<"===Vehicles in All cities except: "<<city<<"==="<<endl;
for(int i=0;i<count;i++){
    if(*li[i]!=city){
        li[i]->display();
    }
}
}

void filterByShippingA(Autoparts *const li,int count)const{    //constant function and constant pointer
    cout<<"===Parts with free shipping"<<"==="<<endl;
for(int i=0;i<count;i++){
    if(li[i].freeShipping){
        li[i].display();}
}}
void filterByPriceA(Autoparts *const li,int count){      //constant function and constant pointer
    cout<<"===Parts with price"<<price<<"==="<<endl;
for(int i=0;i<count;i++){
    if(li[i].price<=price){
        li[i].display();}}}

void filterByBrand(Autoparts *const li,int count)const{    //constant function and constant pointer
cout<<"====Parts by Brand: "<<brand<<"==="<<endl;
for(int i=0;i<count;i++){
    if(li[i].brand==brand){
        li[i].display();}}}};

int main(){
//for vehicles
    listings l1(20,"s1",true);

//for autoparts
  listings l2(20,"a1",false);
    
    Cars v1("Creta",121,"Automatic car","Karachi","Honda","AV23","hatchback",123400,110,129);
    Cars v2("CR-V",122,"Family car","Lahore","Toyota","ZV23","hatchback",34000,300,200);
    Cars v3("BMW",123,"Automatic car","Karachi","Suzuki","AN23","SUV",40000,220,190);
    Cars v4("land Cruiser",124,"Big car","Islamabad","Toyata","AV45","hatch back",135800,250,52);
    Cars v5("Grande Panda",125,"Small car","Peshawar","Honda","AV13","Sedan",123200,75,200);

    Autoparts a1(111," Digital Speedometer",5330,"GPS","HD LED Display,Dual Speed Units");
    Autoparts a2(112," FLYWHEEL",65000,"CHANGAN","steel disc that connects the engine crankshaft to the automatic torque converter.");
    Autoparts a3(113," Car Covers",10999,"Hunter Top","PVC and Non Woven Fabric");
    Autoparts a4(114," Air Filter ",1800,"Genuine"," designed for the Nissan Note (E-Power / SNE13).");
    Autoparts a5(115," WHEEL BEARING",40000,"AUDI","flange size of 102 mm.");  
    
    
Bikes bi1("Yamaha R15", 201, "Sports Bike", "Karachi", "Yamaha", "R15 V4", "Sport", 550000, 40, 150);
Bikes bi2("Honda CG125", 202, "Commuter Bike", "Lahore", "Honda", "CG125", "Standard", 180000, 45, 125);
Bikes bi3("Suzuki GS150", 203, "Touring Bike", "Islamabad", "Suzuki", "GS150", "Cruiser", 220000, 42, 150);
Bikes bi4("Kawasaki Ninja", 204, "Superbike", "Karachi", "Kawasaki", "Ninja ZX-6R", "Sport", 1200000, 35, 600);

listings l3(10, "BikeSeller", true); 
l3.AddVList(&bi1);
l3.AddVList(&bi2);
l3.AddVList(&bi3);
l3.AddVList(&bi4);


Forum f1;
    Buyer b1(12,"Ali","Hyderabad",20,"Latifabad-Phase2",0332345645,&f1,11);
    Buyer b2(13,"Aliyan","karachi",30,"Defense Phase 11",0332345645,&f1,12);
    Buyer b3(14,"Ahmed","Lahore",34,"Cantt",0332345645,&f1,12);
     Seller    s1("Xavier",14,29,"Islamabad",&l1,&f1);
    Admin ad1(12,"John","Karachi",&l1,&f1,34);

l1.AddVList(&v1);
l1.AddVList(&v2);
l1.AddVList(&v3);
l1.AddVList(&v4);

l2.AddAList(&a1);
l2.AddAList(&a2);
l2.AddAList(&a3);
l2.AddAList(&a4);


    filterItems fI(120000,"Honda","Karachi","Audi","Hatchback","Filter Items");
                //ARRAY OF OBJECTS
Vehicle *vArray[4]{&v1,&v2,&v3,&v4};
Autoparts aArray[4]{a1,a2,a3,a4};
//virtual function implementation calling through base pointer
for(int i=0;i<4;i++){
    vArray[i]->display();
}

int choose;
cout<<"1-Buyer\n 2-Seller\n 3-Admin"<<endl;
cin>>choose;
switch (choose)
{
case 1:
    int option;
    cout<<"1-View Item Vehicles & Vehicles\n 2-Filter & Search Mode\n 3-Send Message to Seller\n4-Add to Favourites & View Favourites\n5-Add to Cart+View Cart+Bill\n6-Post Review\n 7-Post in forum\n 8-View all Buyers\n 9-Find Best Product"<<endl;
    cin>>option;
    switch(option){
        case 1:
l1.displayV();
l2.displayA();
l3.displayV();
        break;
          case 2:
          cout<<"======Applying filter======"<<endl;
fI.filterByCityV(vArray,4);
fI.filterByMakeV(vArray,4);
fI.filterByPriceA(aArray,4);
fI.filterByBrand(aArray,4);
v1.matchesMake("Honda");
        break;
          case 3:
b2.SendMessage(&s1);
        break;
          case 4:
b1.addVToFavourites(&v5);
b1.addVToFavourites(&bi2);
b2.addAToFavourites(&a1);
b1.viewFavourites();
b2.viewFavourites();
        break;
          case 5:
b1.addToCart();
        break;
          case 6:
b1.giveReview();
        break;
          case 7:
b3.PostonForum();
b1.addReply();
f1.incrementViews();

        break;
case 8:
b1.showDetails();
b2.showDetails();
b3.showDetails();

break;
case 9:
// oeprator overloading this overloading helps user to find out the better option from two it has few factors and as per that points are added and the one with more point is declared better
cout<<"====Find Better Car in terms of budget, mileage and fuel consumption==="<<endl;
if(v1>v2){
    cout<<"---Better Car is---"<<endl;
    cout<<v1.getname()<<"with budget: "<<v1.getBudget()<<", mileage:"<<v1.getMilage()<<" and fuel consumption: "<<v1.getFC()<<endl;
}
else{
     cout<<"---Better Car is---"<<endl;
    cout<<v2.getname()<<"with budget:"<<v2.getBudget()<<", mileage:"<<v2.getMilage()<<"and fuel consumption: "<<v2.getFC()<<endl;
}
break;
    }
    break;

case 2:
int option1;
cout<<"Choose: \n1-Add Vehicles& auto \n 2-Post Add\n  3-Post On forum";
cin>>option1;
switch(option1)
{case 1:
    s1.addVehicles(&v5);
    s1.addAuto(&a5);
break;

case 2:
s1.postAdd();
s1.displayAdverts();

break;

case 3:
s1.PostonForum();

s1.addReply();
f1.incrementViews();

break;
}
    break;
case 3:
ad1.approveListing();
ad1.removeListings();
ad1.display();


    break;
}
//Since both are static functions they are directly being called from class
Vehicle::showCount();
Autoparts::showCount();




return 0;
}