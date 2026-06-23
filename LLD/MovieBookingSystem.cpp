#include<bits/stdc++.h>
using namespace std;
enum SeatType{
    PREMIUM,REGULAR,RECLINER
};
class Movie{
    private:
    int movieId;
    string title;
    int duration;
    string genre;
    public:
    Movie(int movieId,string title,int duration,string genre)
    {
        this->movieId=movieId;
        this->title=title;
        this->duration=duration;
        this->genre=genre;

    }
    int getMovieId()
    {
        return this->movieId;
    }
    string getMovieTitle()
    {
        return title;
    }
    int getDuration()
    {
        return this->duration;
    }
    string getGenre()
    {
        return this->genre;
    }

};
class User{
   private:
   int userId;
   string userName;
   public:
   User(int userId,string userName)
   {
    this->userId=userId;
    this->userName=userName;
   }
   int getUserId()
   {
    return this->userId;
   }
   string getUserName()
   {
    return this->userName;
   }
};
class Seat{
    private:
    int seatId;
    char row;
    SeatType seatType;
    int price;
    public:
    Seat(int seatId,char row,SeatType seatType,int price)
    {
        this->seatId=seatId;
        this->price=price;
        this->row=row;
        this->seatType=seatType;
    }
    int getSeatId()
    {
        return seatId;
    }
    char getRow()
    {
        return row;

    }
    SeatType getSeatType()
    {
        return seatType;
    }
    int getPrice()
    {
        return price;
    }
};
class Screen{
    
    private:
    int screenId;
    map<int,Seat*>seats;
    public:
    Screen(int screenId)
    {
        this->screenId=screenId;  
    }
    void addSeat(Seat*seat)
    {
        
        seats[seat->getSeatId()]=seat;
    }
    int getScreenId()
    {
        return screenId;
    }
    Seat* getSeatById(int seatId)
    {
        if(seats.find(seatId) == seats.end())
            return nullptr;

        return seats[seatId];
    }
    map<int,Seat*>& getSeats()
    {
        return seats;
    }

};
class Show{
    private:
    int showId;
    Movie*movie;
    Screen*screen;
    string showTime;
    map<int,bool>seatAvailable;
    
    public:
    Show(int showId,Movie*movie,Screen*screen,string showTime)
    {
        this->showId=showId;
        this->movie=movie;
        this->screen=screen;
        this->showTime=showTime;
        for(auto seat: screen->getSeats())
        {
            seatAvailable[seat.second->getSeatId()]=true;
        }
    }
    int getShowId()
    {
        return showId;
    }
    Movie* getMovie()
    {
        return movie;
    }
    Screen* getScreen()
    {
        return screen;
    }
    string getShowTime()
    {
        return showTime;
    }
    bool isSeatAvailable(int seatId)
    {
        if(seatAvailable.find(seatId)==seatAvailable.end())
         return false;
        return seatAvailable[seatId];
    }
    void bookSeat(int seatId)
    {
        if(!isSeatAvailable(seatId))
            cout<<"Sorry ! already booked. Try another. "<<endl;
        else
        {
            seatAvailable[seatId]=false;
            cout<<"Seat Booked"<<endl;
        }
    }
};
class Booking{
    private:
    int bookingId;
    User*user;
    Show*show;
    vector<Seat*>bookedSeats;
    time_t bookingTime;
    int totalAmount=0; 
    public:
    Booking(int bookingId,User*user,Show*show,vector<Seat*>&bookedSeats,time_t bookingTime)
    {
       this->bookingId=bookingId;
       this->user=user;
       this->bookedSeats=bookedSeats;
       this->bookingTime=bookingTime;
       this->show=show;
       for(auto it :bookedSeats)
       {
         totalAmount+=it->getPrice();
       }

    }
    int getBookingId()
    {
        return bookingId;
    }
    User* getUser()
    {
        return user;
    }
    Show* getShow()
    {
        return show;
    }
    time_t getBookingTime()
    {
        return bookingTime;
    }
     vector<Seat*> getBookedSeats()
    {
        return bookedSeats;
    }
    int getTotalAmount()
    {
        return totalAmount;
    }

};
class MovieBookingSystem{
    
    private:

    map<int,Movie*> movies;
    map<int,User*> users;
    map<int,Show*> shows;
    map<int,Booking*> bookings;

    int bookingId = 1;

    public:

    void addMovie(Movie* movie)
    {
        movies[movie->getMovieId()] = movie;
    }

    void addUser(User* user)
    {
        users[user->getUserId()] = user;
    }

    void addShow(Show* show)
    {
        shows[show->getShowId()] = show;
    }

    void createBooking(
        int userId,
        int showId,
        vector<int> seatIds)
    {
        // Validate User
        if(users.find(userId) == users.end())
        {
            cout << "User not found" << endl;
            return;
        }

        // Validate Show
        if(shows.find(showId) == shows.end())
        {
            cout << "Show not found" << endl;
            return;
        }

        User* user = users[userId];
        Show* show = shows[showId];

        vector<Seat*> bookedSeats;

        // Validate all seats first
        for(auto seatId : seatIds)
        {
            if(!show->isSeatAvailable(seatId))
            {
                cout << "Seat "
                     << seatId
                     << " is not available"
                     << endl;
                return;
            }
        }

        // Book seats
        for(auto seatId : seatIds)
        {
            show->bookSeat(seatId);

            Seat* seat =
                show->getScreen()
                    ->getSeatById(seatId);

            bookedSeats.push_back(seat);
        }

        Booking* booking =
            new Booking(
                bookingId++,
                user,
                show,
                bookedSeats,
                time(0));

        bookings[booking->getBookingId()]
            = booking;

        cout << "Booking Successful" << endl;

        cout << "Total Amount : "
             << booking->getTotalAmount()
             << endl;
    }

    Booking* getBooking(int bookingId)
    {
        if(bookings.find(bookingId)
            == bookings.end())
            return nullptr;

        return bookings[bookingId];
    }

};
int main()
{
  
    return 0;
}