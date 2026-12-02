#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <deque>
#include <string>
#include <limits>
using namespace std;

struct Cake{
    int id;
    string name;
    int price;
};

struct Order{
    int orderID;
    string customerName;
    string creatureType;
    string cakeName;
    int price;
};


vector<Cake> cakeMenu;
queue<Order> pendingOrders;
stack<Order> preparedCakes;
deque<Order> expressOrders;

int coins = 100;
int totalCustomers = 0;
int nextOrderID =1;
int completedOrders = 0;


void welcome(){
    cout<<"Welcome to your Magical Bakery!"<<endl;
    cout<<"Serve fantasy creatures."<<endl;
    cout<<"Prepare magical cakes."<<endl;
    cout<<"Become a famous Royal Baker!"<<endl;
}

void displayCakeMenu(){
    if(cakeMenu.empty()){
        cakeMenu.push_back({1,"Dragon Fire Cupcake" ,30});
        cakeMenu.push_back({2,"Unicorn Rainbow Cake",50});
        cakeMenu.push_back({3,"Fairy Strawberry Cake" ,40});
        cakeMenu.push_back({4,"Monster Chocolate Cake",35});
    }
    cout << "\n--- CAKE MENU ---" << endl;

    int n = cakeMenu.size();
    for(int i=0; i<n; i++){
        cout<<"ID"<<cakeMenu[i].id<<endl;
        cout<<"Cake"<<cakeMenu[i].name<<endl;
        cout<<"Price"<<cakeMenu[i].price<<endl;
    }
}


void addOrders(){
    Order temp;
    
    cout<<"Enter Name :"<<endl;
    cin>>ws;
    getline(cin,temp.customerName);

    cout<<"Enter Creature type :"<<endl;
    cin>>ws;
    getline(cin,temp.creatureType);

    cout<<"Enter cake name :"<<endl;
    cin>>ws;
    getline(cin,temp.cakeName);

    displayCakeMenu();

    int Choice; 

    bool found = false;

    cout<<"Enter choice :"<<endl;
    cin>>Choice;

    for(int i=0 ; i<cakeMenu.size() ;i++){
        if(Choice==cakeMenu[i].id){
            temp.cakeName = cakeMenu[i].name;
            temp.price = cakeMenu[i].price;

            found = true;
            break;
        }  
    }
    if(!found){
        cout<<"Invalid"<<endl;
        return;
    }
    temp.orderID = nextOrderID;
    nextOrderID++;

    pendingOrders.push(temp);
    totalCustomers++;

    cout << "\nOrder Added Successfully!\n";
    cout << "Your Order ID is: " << temp.orderID << endl;
};
void viewPendingOrders(){
    if (pendingOrders.size()==0) {
        cout<<"No Orders"<<endl ;
        return;
    }
    int pending = 0;
    queue<Order> temp = pendingOrders ;
    while(!temp.empty()){
        Order x = temp.front();
        cout << "\nCustomer Name: " << x.customerName << endl;
        cout << "Order ID: " << x.orderID << endl;
        cout << "Creature Type: " << x.creatureType << endl;
        cout << "Cake Name: " << x.cakeName << endl;
        cout << "Price: " << x.price << endl;

        temp.pop();
        pending++;
    } 
    cout<<"No. of pending orders: " <<pending <<endl;
}

void cancelOrder(){
    if(pendingOrders.empty()) {
        cout<<"No pending orders to cancel";
        return;
    }
    int id;
    cout<<"Enter your order ID :"<<endl;
    cin>>id;

    queue<Order> temp; 
    bool mil = false;

    while(!pendingOrders.empty()){
        Order x = pendingOrders.front();
        if(x.orderID==id){
            mil = true;
        }
        else{
            temp.push(x);
        }
        pendingOrders.pop();
    }
    while(!temp.empty()){
        pendingOrders.push(temp.front());
        temp.pop();
    }
    if (mil) {
        cout << "Order Cancelled Successfully!" << endl;
    }
    else {
        cout << "Order ID Not Found!" << endl;
    }
    
}

void serveCustomer(){
    if(pendingOrders.empty()) {
        cout<<"No pending orders to serve";
        return;
    } 

    Order x = pendingOrders.front();
    cout << "\nCustomer Name: " << x.customerName << endl;
    cout << "Order ID: " << x.orderID << endl;
    cout << "Creature Type: " << x.creatureType << endl;
    cout << "Cake Name: " << x.cakeName << endl;
    cout << "Price: " << x.price << endl;

    coins+= x.price;
    completedOrders++;

    pendingOrders.pop();
}

void preparedCake(){
    if(pendingOrders.empty()) {
        cout<<"No pending orders to prepare"<<endl;
        return;
    }
    Order x = pendingOrders.front();
    cout << "\nCustomer Name: " << x.customerName << endl;
    cout << "Order ID: " << x.orderID << endl;
    cout << "Creature Type: " << x.creatureType << endl;
    cout << "Cake Name: " << x.cakeName << endl;
    cout << "Price: " << x.price << endl;

    preparedCakes.push(x);

    coins+=x.price;

    completedOrders+=1;

    pendingOrders.pop();

    cout<<"Cake Prepared Successfully!"<<endl;

}

void viewPreparationHistory(){
    int count = 0;
    if(preparedCakes.empty()){
        cout<<"No preparation history"<<endl;
        return;
    }
    stack<Order> temp = preparedCakes;

    while(!temp.empty()){
        Order x = temp.top();
        cout << "\nCustomer Name: " << x.customerName << endl;
        cout << "Order ID: " << x.orderID << endl;
        cout << "Creature Type: " << x.creatureType << endl;
        cout << "Cake Name: " << x.cakeName << endl;
        cout << "Price: " << x.price << endl;

        count++;

        temp.pop();
    }
    cout << "Total Prepared Cakes: " << count << endl;
}

void undoPreparation(){
    if(preparedCakes.empty()){
        cout<<"No preparation to undo"<<endl;
        return;
    }
    Order x = preparedCakes.top();
    cout << "\nCustomer Name: " << x.customerName << endl;
    cout << "Order ID: " << x.orderID << endl;
    cout << "Creature Type: " << x.creatureType << endl;
    cout << "Cake Name: " << x.cakeName << endl;
    cout << "Price: " << x.price << endl;

    preparedCakes.pop();

    coins-=x.price;

    completedOrders-=1;

    cout<<"Preparation Undo Successfully!"<<endl;
    cout<<"Updated Coins: "<<coins<<endl;
    cout<<"Remaining completed orders : "<<completedOrders<<endl;
}

void searchPreparation(){
    if(preparedCakes.empty()){
        cout<<"No preparation to undo"<<endl;
        return;
    }
    int id;
    bool found = false;
    cout<<"Enter order ID: "<<endl;
    cin>>id;

    stack<Order> temp = preparedCakes;

    while(!temp.empty()){
        Order x = temp.top();
        if(x.orderID==id){
            cout << "\nCustomer Name: " << x.customerName << endl;
            cout << "Order ID: " << x.orderID << endl;
            cout << "Creature Type: " << x.creatureType << endl;
            cout << "Cake Name: " << x.cakeName << endl;
            cout << "Price: " << x.price << endl;
            found = true;
        }
        temp.pop();
    }
    if(!found){
        cout << "Order ID Not Found" << endl;
    }

}
int delivery[5];
int front = -1;
int rear = -1;
int size = 5;

void addDelivery(){
    if((rear + 1) % size == front){
        cout<<"Delivery Queue Full"<<endl;
        return;
    }
    int id;
    cout<<"Enter Order ID :"<<endl;
    cin>>id;

    if(front==-1){
        front=0;
    }
    rear = (rear+1)% size;
    delivery[rear] = id;
    cout<<"Delivery has been added "<<endl;
    
}

void completeDelivery(){
    if(front==-1){
        cout<<"No Deliveries Pending"<<endl;
        return;
    }
    cout<<"Completed Order ID: "<<delivery[front]<<endl;

    if(front == rear){
        front = rear = -1;
    }   
    else{
        front = (front + 1)% size;
    }
    cout<<"Delivery Complete"<<endl;
}

void viewDeliveries(){
    if(front== -1){
       cout<<"No Deliveries"<<endl; 
       return;
    }
    int i = front;
    while(true){
        cout<<"Order ID" <<delivery[i]<<endl;
        if(i==rear) break;
        else (i = (i + 1)% size);
    }
}
void deliveryMenu() {

    int choice;

    do {
        cout << "\n--- MAGICAL DELIVERY COUNTER ---" << endl;
        cout << "1. Add Delivery" << endl;
        cout << "2. Complete Delivery" << endl;
        cout << "3. View Deliveries" << endl;
        cout << "4. Exit" << endl;

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addDelivery();
                break;

            case 2:
                completeDelivery();
                break;

            case 3:
                viewDeliveries();
                break;

            case 4:
                cout << "Exiting Delivery Counter..." << endl;
                break;

            default:
                cout << "Invalid Choice!" << endl;
        }

    } while (choice != 4);
}


void expressOrder(){
    string name;
    int price;
    int choice;
    Order temp;

    cout << "Enter Customer Name: ";
    cin >> ws;
    getline(cin, temp.customerName);

    cout << "Enter Creature Type: ";
    getline(cin, temp.creatureType);

    cout << "Enter Cake Name: ";
    getline(cin, temp.cakeName);

    cout << "Enter Price: ";
    cin >> temp.price;

    temp.orderID = nextOrderID++;

    cout << "\n1. Normal Order" << endl;
    cout << "2. Urgent Order" << endl;
    cout << "Enter Choice: ";
    cin >> choice;

    if(choice ==1){
        expressOrders.push_back(temp);
        cout << "Normal Order Added at Rear!" << endl;
    }  
    else if(choice ==2){
        expressOrders.push_front(temp);
        cout << "Urgent Order Added at Front!" << endl;
    } 
    else{
        cout << "Invalid Choice!" << endl;
        return;
    } 
}

void viewExpressOrders(){
    if (expressOrders.empty()) {
        cout << "No Express Orders!" << endl;
        return;
    }

    int count = 0 ;

    if(!expressOrders.empty()){
        for(int i =0 ; i<expressOrders.size();i++){
            Order x = expressOrders[i];
            cout<<"Customer Name :"<<x.customerName;
            cout<<"Customer OrderID :"<<x.orderID;
            cout<<"Cake Name :"<<x.cakeName;
            cout<<"Price :"<<x.price;
            count++;
        }
        cout<<"Total pending orders :"<<count;
    }
}

void searchExpressOrder(){

    if(expressOrders.empty()){
        cout << "No Express Orders" << endl;
        return;
    }
    int id; 
    bool found = false;
    cout<<"Order ID:"<<endl;
    cin>>id;

    if(!expressOrders.empty()){
        for(int i =0 ; i<expressOrders.size();i++){
            Order x = expressOrders[i];
            if(id == x.orderID){
                cout<<"Customer Name :"<<x.customerName;
                cout<<"Customer OrderID :"<<x.orderID;
                cout<<"Cake Name :"<<x.cakeName;
                cout<<"Price :"<<x.price;
                found = true;
            }
        }
        if(found==false){
            cout<<"Not Found"<<endl;
            return;
        } 
    }
}
void expressDeskMenu() {

    int choice;

    do {
        cout << "\n--- MAGICAL EXPRESS DESK ---" << endl;
        cout << "1. Add Express Order" << endl;
        cout << "2. Serve First Order" << endl;
        cout << "3. Remove Last Order" << endl;
        cout << "4. View Express Orders" << endl;
        cout << "5. Search Express Order" << endl;
        cout << "6. Exit" << endl;

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                expressOrder();
                break;

            case 2:
                viewExpressOrders();
                break;

            case 3:
                searchExpressOrder();
                break;

            case 4:
                cout << "Exiting Express Desk..." << endl;
                break;

            default:
                cout << "Invalid Choice!" << endl;
        }

    } while (choice != 4);
}

int main() {
    int choice;

    welcome();

    do {
        cout << "\n========== MAGICAL BAKERY ADVENTURE ==========" << endl;

        cout << "1. Display Cake Menu" << endl;
        cout << "2. Add Customer Order" << endl;
        cout << "3. View Pending Orders" << endl;
        cout << "4. Cancel Order" << endl;
        cout << "5. Serve Customer" << endl;
        cout << "6. Prepare Cake & View History" << endl;
        cout << "7. Undo Last Preparation" << endl;
        cout << "8. Search Preparation History" << endl;
        cout << "9. Magical Delivery Counter" << endl;
        cout << "10. Express Order Desk" << endl;
        cout << "11. Exit Bakery" << endl;

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                displayCakeMenu();
                break;

            case 2:
                addOrders();
                break;

            case 3:
                viewPendingOrders();
                break;

            case 4:
                cancelOrder();
                break;

            case 5:
                serveCustomer();
                break;

            case 6:
                preparedCake();
                viewPreparationHistory();
                break;

            case 7:
                undoPreparation();
                break;

            case 8:
                searchPreparation();
                break;

            case 9:
                deliveryMenu();
                break;

            case 10:
                expressDeskMenu();
                break;

            case 11:
                cout << "Thank You for Visiting Magical Bakery!" << endl;
                break;

            default:
                cout << "Invalid Choice! Try Again." << endl;
        }

    } while (choice != 11);

    return 0;
}