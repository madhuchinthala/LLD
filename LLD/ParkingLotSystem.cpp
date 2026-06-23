#include <bits/stdc++.h>
using namespace std;
enum VehicleType{
    BIKE,CAR,TRUCK
};
enum SlotType{
    BIKE_SPOT,COMPACT_SPOT,LARGE_SPOT
};
class Vehicle{
  private:
  string number;
  VehicleType type;
  public:
  Vehicle(string number,VehicleType type)
  {
       this->number=number;
       this->type=type;
  }
  string getNumber()
  {
    return this->number;
  }
  VehicleType getType()
   {
    return this->type;
   }
};
class Car:public Vehicle{
     public:
     Car(string number):Vehicle(number,CAR)
     {

     }
};
class Bike:public Vehicle{
     public:
     Bike(string number):Vehicle(number,BIKE)
     {

     }
};
class Truck:public Vehicle{
     public:
     Truck(string number):Vehicle(number,TRUCK)
     {

     }
};
class ParkingSlot{
     private:
     int slotid;
    bool occupied;
    SlotType type;
    Vehicle*parkedVehicle;
    public:
    ParkingSlot(int number,SlotType type)
    {
        slotid=number;
        occupied=false;
        parkedVehicle=nullptr;
        this->type=type;
    }
    bool isAvailable()
    {
        return !occupied;
    }
    bool canParkVehicle(Vehicle *v)
    {
       
        if(v->getType()==BIKE &&(this->type==BIKE_SPOT || this->type==COMPACT_SPOT) ) return true;
        if(v->getType()==CAR &&(this->type==LARGE_SPOT || this->type==COMPACT_SPOT) ) return true;
        if(v->getType()==TRUCK &&(this->type==LARGE_SPOT) ) return true;
        return false;
    }
    void parkVehicle(Vehicle*vehicle)
    {
      if(!occupied)
    {
    occupied = true;
    parkedVehicle = vehicle;
     }
        
    }
    void removeVehicle()
    {
        occupied=false;
        parkedVehicle=nullptr;
    }
    int getSlotNumber()
    {
        return this->slotid;
    }
    Vehicle* getParkedVehicle()
    {
        return this->parkedVehicle;
    }
};
class Ticket{
    private:
    int ticketId;
    Vehicle*vehicle;
    ParkingSlot*slot;
    time_t entryTime;
    public:
    Ticket(int ticketId,Vehicle*v,ParkingSlot*p,time_t entryTime)
    {
        this->ticketId=ticketId;
        this->vehicle=v;
        this->slot=p;
        this->entryTime=entryTime; 
    }
    int getTicketId()
    {
       return this->ticketId;
    }
    Vehicle* getVehicle()
    {
        return this->vehicle;
    }
    ParkingSlot* getSlot()
    {
        return this->slot;
    }
    int getTime()
    {
        return entryTime;
    }
};
class PaymentStrategy{
    public:
  virtual int calculateFee(int hours)=0;
};
class BikePayment:public PaymentStrategy{
      int fee=50;
      public:
      int calculateFee(int hours) override
      {
        return fee*hours;
      }
};
class CarPayment:public PaymentStrategy{
      int fee=100;
      public:
      int calculateFee(int hours) override
      {
        return fee*hours;
      }
};
class TruckPayment:public PaymentStrategy{
      int fee=200;
      public:
      int calculateFee(int hours) override
      {
        return fee*hours;
      }
};
class PaymentFactory{
     public:
      static PaymentStrategy* getStrategy(VehicleType v)
     {
         if(v==BIKE)
            return  new BikePayment();
         if(v==CAR)
            return new CarPayment();
         if(v==TRUCK)
            return new TruckPayment();
        return nullptr;
     }
     

};
class ParkingLot{
    private:
    vector<ParkingSlot*>slots;
    map<string,Ticket*>tickets;
    int ticketId=1;
    public:
    ParkingLot(int number)
    {
        for(int i=1;i<=number;i++)
        {
            if(i<number/3)
            slots.push_back(new ParkingSlot(i,BIKE_SPOT));
            else if(i<number*2/3)
            slots.push_back(new ParkingSlot(i,COMPACT_SPOT));
            else if(i<=number)
            slots.push_back(new ParkingSlot(i,LARGE_SPOT));
        }
    }
    
    void parkVehicle(Vehicle*v){
       
        for(auto slot : slots)
        {   
            if(slot->isAvailable() && slot->canParkVehicle(v))
            {   
                slot->parkVehicle(v);
                Ticket*t= generateTicket(v,slot);
                tickets[v->getNumber()]=t;
                cout<<v->getNumber()<<" parked at the slot no:"<<slot->getSlotNumber()<<endl;
                return;
            }
            
        }
        cout<<"No slots Available"<<endl;
    }
    Ticket* generateTicket(Vehicle*v,ParkingSlot*slot)
    {
        
        return new Ticket(ticketId++,v,slot,time(0));
    }
    void removeVehicle(string number){
        if(tickets.find(number)!=tickets.end()) 
        {  
            Ticket*ticket=tickets[number];
            ParkingSlot*slot=ticket->getSlot();
            Vehicle *v=ticket->getVehicle();
            cout<<v->getNumber()<<"is removed from the slot no : "<<slot->getSlotNumber()<<endl;
            slot->removeVehicle();
             int total_time=difftime(time(0),ticket->getTime());
            int amount=calculateFee(v->getType(),max(1,total_time/3600));
            cout<<"You have to pay "<<amount<<"Rupees"<<endl;
            delete ticket;
            tickets.erase(number);
            return;
        }
        cout<<"The vehicle "<<number<<" is not parked at any of the available slots"<<endl;
    }
    void displaySlots()
    {
         int cnt=0;
        for(auto slot : slots)
        {
           
            if(slot->isAvailable())
            {
               cnt++;
            }
        }
        cout<<"There are "<<cnt<<" slots Available"<<endl;
        cout<<"Hurry UP!"<<endl;
    }
    int calculateFee(VehicleType v,int t)
    {
        PaymentStrategy* payment=PaymentFactory::getStrategy(v);
        int amount= payment->calculateFee(t);

        delete payment;
        return amount;
    }
    
};
int main()
{
    ParkingLot p(100);
    Vehicle*v1=new Car("0631");
    Vehicle*v2=new Bike("0328");
    Vehicle*v3=new Truck("2749");
    p.parkVehicle(v1);
    p.parkVehicle(v2);
    p.displaySlots();
    p.parkVehicle(v3);
    p.removeVehicle("0637");
    p.displaySlots();
    p.removeVehicle("1234");
    p.displaySlots();
    delete v1;
    delete v2;
    delete v3;
    return 0;
}