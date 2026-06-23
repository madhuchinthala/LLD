#include <bits/stdc++.h>
using namespace std;
enum BookType{
    NORMAL,PREMIUM
};
class Book{
    private:

    int bookId;
    string title;
    string author;
    bool availability;
    BookType type;
    public:
    Book(int bookId,string title,string author,BookType type)
    {
        this->bookId=bookId;
        this->title=title;
        this->author=author;
        this->availability=true;
        this->type=type;
    }
    BookType getType()
    {
        return type;
    }
    int getBookId()
    {
        return bookId;
    }
    string getBookTitle()
    {
        return title;
    }
    string getAuthor()
    {
        return author;
    }
    bool isAvailable()
    {
        return availability;
    }
    void issueBook()
    {
        if(isAvailable())
        {
            availability=false;
        }
        else{
            cout<<"Book Not Available"<<endl;
        }
    }
    void returnBook()
    {
        if(!availability)
        availability=true;    
    }

};
class Member{
    private:

    int memberId;
    string name;
    public:

    Member(int memberId,string name)
    {
        this->memberId=memberId;
        this->name=name;
    }
    int getMemberId()
    {
        return memberId;
    }
    string getMemberName()
    {
       return name;
    }
    
};
class IssueRecord{
    private:
    int issueId;
    Book*book;
    Member*member;
    time_t issueDate;
    public:
    IssueRecord(int issueId,Book*book,Member*member)
    {
        this->issueId=issueId;
        this->book=book;
        this->member=member;
        issueDate=time(0);
    }
    int getIssueId()
    {
        return issueId;
    }
    Book*getBook()
    {
        return book;
    }
    Member*getMember()
    {
        return member;
    }
    time_t getIssueDate()
    {
        return issueDate;
    }

};
class FineStrategy{
    public:
    virtual int calculateFee(int days)=0;
};
class NormalBookFee: public FineStrategy{
    public:
    int calculateFee(int days) override
    {
         return 50*days;
    }
};
class PremiumBookFee: public FineStrategy{
      public:
    int calculateFee(int days) override
    {
         return 100*days;
    }
};
class PaymentFactory{
     public:
     static FineStrategy* getStrategy(BookType type){
        if(type==NORMAL)
          return new NormalBookFee();
        else if(type==PREMIUM)
          return new PremiumBookFee();
          return nullptr;
     }
};
class Librarian{
    private:

    map<int,Book*>books; // {bookId,Book*}
    map<int,Member*>members; //{memberId,Member*}
    map<int,IssueRecord*>activeIssues; // {bookId,IssueRecord*}
    int issueId=1;
    
    public:

    void addBook(Book*book)
    {
        books[book->getBookId()]=book;
    }
    void addMember(Member*member)
    {
        members[member->getMemberId()]=member;
    }
    void issueBook(int bookId,int memberId)
    {
        if(books.find(bookId)==books.end()) {cout<<"Book not Found"<<endl;return;}
        if(members.find(memberId)==members.end()) {cout<<"Member not found"<<endl;return;}
        Book*book=books[bookId];
        Member*member=members[memberId];
        
        if(book->isAvailable())
        { book->issueBook();
        activeIssues[bookId]=new IssueRecord(issueId++,book,member);}
        else
        cout<<"Book Not available"<<endl;
         
    }
    void returnBook(int bookId)
    {
        if(books.find(bookId)==books.end()) {cout<<"Book not found"<<endl;return;}
        Book*book=books[bookId];
        if(activeIssues.find(bookId)!=activeIssues.end()){
        IssueRecord*issueRecord= activeIssues[bookId];
        time_t currTime=time(0);
        int total_time=difftime(currTime,issueRecord->getIssueDate());
        int total_days=total_time/(60*60*24);
        if(total_days>7)
        {int amount=calculateFee(book->getType(),total_days-7);
            cout<<"You have to pay fine of :"<<amount<<"rupees/-"<<endl;
        }
        else cout<<"No late fee"<<endl;
        activeIssues.erase(bookId); 
        book->returnBook();
        delete issueRecord;  }
        else{
            cout<<"Book is not issued"<<endl;
        }
    }
    int calculateFee(BookType b, int late_days)
    {
        FineStrategy*strategy=PaymentFactory::getStrategy(b);
        int amount= strategy->calculateFee(late_days);
        delete strategy;
        return amount;
    }
};
int main()
{
    
    return 0;
}