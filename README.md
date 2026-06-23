# 📚 Low-Level Design (LLD) Systems in C++

> A collection of three Object-Oriented Low-Level Design implementations demonstrating real-world system modeling using C++ — featuring design patterns like **Strategy**, **Factory**, and **Polymorphism**.

---

## 📑 Table of Contents

- [Overview](#overview)
- [1. Library Management System](#1-library-management-system)
- [2. Movie Booking System](#2-movie-booking-system)
- [3. Parking Lot System](#3-parking-lot-system)
- [Design Patterns Used](#design-patterns-used)
- [How to Compile & Run](#how-to-compile--run)

---

## Overview

| # | System | File | Key Classes | Design Patterns |
|---|--------|------|-------------|-----------------|
| 1 | Library Management | `LibraryManagement.cpp` | Book, Member, Librarian, IssueRecord | Strategy, Factory |
| 2 | Movie Booking | `MovieBookingSystem.cpp` | Movie, Show, Screen, Seat, Booking | Aggregation, Encapsulation |
| 3 | Parking Lot | `ParkingLotSystem.cpp` | Vehicle, ParkingSlot, Ticket, ParkingLot | Strategy, Factory, Inheritance |

---

## 1. Library Management System

**File:** [`LibraryManagement.cpp`](./LibraryManagement.cpp)

### 📖 Description
A library system that allows a librarian to manage books and members, issue/return books, and automatically calculate late fines using a strategy-based fee system.

---

### 🗂️ Class Diagram

```
┌──────────────┐         ┌──────────────┐
│   <<enum>>   │         │   <<enum>>   │
│   BookType   │         │  (used by    │
│─────────────-│         │  Fine calc)  │
│  NORMAL      │         └──────────────┘
│  PREMIUM     │
└──────┬───────┘
       │ has-a
       ▼
┌──────────────────────────────────────────────────────────┐
│                         Book                             │
│──────────────────────────────────────────────────────────│
│ - bookId: int                                            │
│ - title: string                                          │
│ - author: string                                         │
│ - availability: bool                                     │
│ - type: BookType                                         │
│──────────────────────────────────────────────────────────│
│ + getBookId(): int                                       │
│ + getBookTitle(): string                                 │
│ + getAuthor(): string                                    │
│ + isAvailable(): bool                                    │
│ + issueBook(): void                                      │
│ + returnBook(): void                                     │
└──────────────────────────────────────────────────────────┘

┌──────────────────────────────────────────────────────────┐
│                        Member                            │
│──────────────────────────────────────────────────────────│
│ - memberId: int                                          │
│ - name: string                                           │
│──────────────────────────────────────────────────────────│
│ + getMemberId(): int                                     │
│ + getMemberName(): string                                │
└──────────────────────────────────────────────────────────┘

┌──────────────────────────────────────────────────────────┐
│                      IssueRecord                         │
│──────────────────────────────────────────────────────────│
│ - issueId: int                                           │
│ - book: Book*          ◄── links to Book                 │
│ - member: Member*      ◄── links to Member               │
│ - issueDate: time_t                                      │
│──────────────────────────────────────────────────────────│
│ + getIssueId(): int                                      │
│ + getBook(): Book*                                       │
│ + getMember(): Member*                                   │
│ + getIssueDate(): time_t                                 │
└──────────────────────────────────────────────────────────┘

         ┌─────────────────────────────────┐
         │       <<abstract>>              │
         │        FineStrategy             │
         │─────────────────────────────────│
         │ + calculateFee(days): int = 0   │
         └────────────┬────────────────────┘
                      │
          ┌───────────┴────────────┐
          ▼                        ▼
┌──────────────────┐    ┌──────────────────────┐
│  NormalBookFee   │    │   PremiumBookFee      │
│──────────────────│    │──────────────────────│
│ fee = 50/day     │    │ fee = 100/day         │
└──────────────────┘    └──────────────────────┘
          ▲                        ▲
          └──────────┬─────────────┘
                     │
          ┌──────────────────────┐
          │    PaymentFactory    │   <<Factory>>
          │──────────────────────│
          │ + getStrategy(type)  │
          └──────────────────────┘

┌────────────────────────────────────────────────────────────┐
│                        Librarian                           │
│────────────────────────────────────────────────────────────│
│ - books: map<int, Book*>                                   │
│ - members: map<int, Member*>                               │
│ - activeIssues: map<int, IssueRecord*>                     │
│ - issueId: int                                             │
│────────────────────────────────────────────────────────────│
│ + addBook(Book*): void                                     │
│ + addMember(Member*): void                                 │
│ + issueBook(bookId, memberId): void                        │
│ + returnBook(bookId): void                                 │
│ + calculateFee(BookType, late_days): int                   │
└────────────────────────────────────────────────────────────┘
```

---

### 🔄 Flow Diagram — Issue & Return Book

```
  [Librarian]
      │
      ├─── issueBook(bookId, memberId)
      │         │
      │         ├── Book exists? ──NO──► "Book not Found"
      │         ├── Member exists? ─NO──► "Member not found"
      │         ├── Book available? ─NO─► "Book Not available"
      │         └── YES ──► book.issueBook()
      │                       └──► Create IssueRecord
      │                              └──► Store in activeIssues
      │
      └─── returnBook(bookId)
                │
                ├── Book exists? ──NO──► "Book not found"
                ├── Issue exists? ─NO──► "Book is not issued"
                └── YES ──► Calculate days elapsed
                              │
                              ├── days > 7? ──YES──► calculateFee()
                              │                          └── PaymentFactory → Strategy
                              │                              └── Print fine amount
                              └── days ≤ 7 ──► "No late fee"
                                              └── erase IssueRecord, returnBook()
```

---

### 💰 Fine Calculation

| Book Type | Rate | Example (5 late days) |
|-----------|------|----------------------|
| NORMAL    | ₹50 / day | ₹250 |
| PREMIUM   | ₹100 / day | ₹500 |

> ⏰ Free period: First **7 days** — no fine charged.

---

---

## 2. Movie Booking System

**File:** [`MovieBookingSystem.cpp`](./MovieBookingSystem.cpp)

### 🎬 Description
A cinema booking system where users can browse shows and book seats. Seats are categorized into types with their own prices, and the system validates availability before confirming bookings.

---

### 🗂️ Class Diagram

```
┌──────────────────────────────────────────────────────────┐
│                         Movie                            │
│──────────────────────────────────────────────────────────│
│ - movieId: int                                           │
│ - title: string                                          │
│ - duration: int                                          │
│ - genre: string                                          │
│──────────────────────────────────────────────────────────│
│ + getMovieId(): int                                      │
│ + getMovieTitle(): string                                │
│ + getDuration(): int                                     │
│ + getGenre(): string                                     │
└──────────────────────────────────────────────────────────┘

┌──────────────────────────────────────────────────────────┐
│                          User                            │
│──────────────────────────────────────────────────────────│
│ - userId: int                                            │
│ - userName: string                                       │
│──────────────────────────────────────────────────────────│
│ + getUserId(): int                                       │
│ + getUserName(): string                                  │
└──────────────────────────────────────────────────────────┘

   ┌──────────────┐
   │  <<enum>>    │
   │  SeatType    │
   │──────────────│
   │  PREMIUM     │
   │  REGULAR     │
   │  RECLINER    │
   └──────┬───────┘
          │ has-a
          ▼
┌──────────────────────────────────────────────────────────┐
│                          Seat                            │
│──────────────────────────────────────────────────────────│
│ - seatId: int                                            │
│ - row: char                                              │
│ - seatType: SeatType                                     │
│ - price: int                                             │
│──────────────────────────────────────────────────────────│
│ + getSeatId(): int                                       │
│ + getRow(): char                                         │
│ + getSeatType(): SeatType                                │
│ + getPrice(): int                                        │
└──────────────────────────────────────────────────────────┘

┌──────────────────────────────────────────────────────────┐
│                        Screen                            │
│──────────────────────────────────────────────────────────│
│ - screenId: int                                          │
│ - seats: map<int, Seat*>   ◄── contains Seats            │
│──────────────────────────────────────────────────────────│
│ + addSeat(Seat*): void                                   │
│ + getScreenId(): int                                     │
│ + getSeatById(seatId): Seat*                             │
│ + getSeats(): map<int, Seat*>&                           │
└──────────────────────────────────────────────────────────┘

┌──────────────────────────────────────────────────────────┐
│                          Show                            │
│──────────────────────────────────────────────────────────│
│ - showId: int                                            │
│ - movie: Movie*       ◄── links Movie                    │
│ - screen: Screen*     ◄── links Screen                   │
│ - showTime: string                                       │
│ - seatAvailable: map<int, bool>                          │
│──────────────────────────────────────────────────────────│
│ + getShowId(): int                                       │
│ + getMovie(): Movie*                                     │
│ + getScreen(): Screen*                                   │
│ + isSeatAvailable(seatId): bool                          │
│ + bookSeat(seatId): void                                 │
└──────────────────────────────────────────────────────────┘

┌──────────────────────────────────────────────────────────┐
│                        Booking                           │
│──────────────────────────────────────────────────────────│
│ - bookingId: int                                         │
│ - user: User*           ◄── links User                   │
│ - show: Show*           ◄── links Show                   │
│ - bookedSeats: vector<Seat*>                             │
│ - bookingTime: time_t                                    │
│ - totalAmount: int                                       │
│──────────────────────────────────────────────────────────│
│ + getBookingId(): int                                    │
│ + getUser(): User*                                       │
│ + getShow(): Show*                                       │
│ + getBookedSeats(): vector<Seat*>                        │
│ + getTotalAmount(): int                                  │
└──────────────────────────────────────────────────────────┘

┌──────────────────────────────────────────────────────────┐
│                   MovieBookingSystem                     │
│──────────────────────────────────────────────────────────│
│ - movies: map<int, Movie*>                               │
│ - users: map<int, User*>                                 │
│ - shows: map<int, Show*>                                 │
│ - bookings: map<int, Booking*>                           │
│ - bookingId: int                                         │
│──────────────────────────────────────────────────────────│
│ + addMovie(Movie*): void                                 │
│ + addUser(User*): void                                   │
│ + addShow(Show*): void                                   │
│ + createBooking(userId, showId, seatIds): void           │
│ + getBooking(bookingId): Booking*                        │
└──────────────────────────────────────────────────────────┘
```

---

### 🔄 Flow Diagram — Create Booking

```
  [MovieBookingSystem]
        │
        └─── createBooking(userId, showId, seatIds)
                  │
                  ├── User exists? ──NO──► "User not found"
                  ├── Show exists? ──NO──► "Show not found"
                  │
                  ├── Validate ALL seats first
                  │       └── Any seat unavailable? ──► Return early
                  │
                  └── All seats OK?
                          │
                          ├── For each seatId:
                          │       ├── show.bookSeat(seatId)   → mark false in seatAvailable
                          │       └── fetch Seat* from Screen
                          │
                          ├── Create Booking object
                          │       └── totalAmount = sum of seat prices
                          │
                          └── Store in bookings map
                                  └──► "Booking Successful"
                                       "Total Amount: ₹XXX"
```

---

### 🪑 Seat Types & Pricing

| Seat Type | Description | Price (set at Seat creation) |
|-----------|-------------|------|
| PREMIUM   | Best view, front-center | Highest |
| REGULAR   | Standard seats | Medium |
| RECLINER  | Luxury reclining seats | Highest |

---

---

## 3. Parking Lot System

**File:** [`ParkingLotSystem.cpp`](./ParkingLotSystem.cpp)

### 🚗 Description
A smart parking lot that manages multiple vehicle types (Bike, Car, Truck) across different slot types. It auto-assigns slots, generates tickets on entry, and calculates fees on exit using the Strategy + Factory pattern.

---

### 🗂️ Class Diagram

```
   ┌──────────────┐          ┌──────────────┐
   │  <<enum>>    │          │  <<enum>>    │
   │ VehicleType  │          │  SlotType    │
   │──────────────│          │──────────────│
   │  BIKE        │          │  BIKE_SPOT   │
   │  CAR         │          │  COMPACT_SPOT│
   │  TRUCK       │          │  LARGE_SPOT  │
   └──────┬───────┘          └──────┬───────┘
          │ has-a                   │ has-a
          ▼                         ▼
┌──────────────────────┐   ┌──────────────────────────┐
│       Vehicle        │   │       ParkingSlot         │
│──────────────────────│   │──────────────────────────│
│ - number: string     │   │ - slotId: int             │
│ - type: VehicleType  │   │ - occupied: bool          │
│──────────────────────│   │ - type: SlotType          │
│ + getNumber()        │   │ - parkedVehicle: Vehicle* │
│ + getType()          │   │──────────────────────────│
└──────────┬───────────┘   │ + isAvailable(): bool     │
           │               │ + canParkVehicle(v): bool │
    ┌──────┼──────┐        │ + parkVehicle(v): void    │
    ▼      ▼      ▼        │ + removeVehicle(): void   │
  ┌───┐  ┌───┐  ┌─────┐   │ + getSlotNumber(): int    │
  │Car│  │Bike│ │Truck│   └──────────────────────────┘
  └───┘  └───┘  └─────┘
  (inherit Vehicle with fixed VehicleType)

┌──────────────────────────────────────────────────────────┐
│                         Ticket                           │
│──────────────────────────────────────────────────────────│
│ - ticketId: int                                          │
│ - vehicle: Vehicle*     ◄── links Vehicle                │
│ - slot: ParkingSlot*    ◄── links Slot                   │
│ - entryTime: time_t                                      │
│──────────────────────────────────────────────────────────│
│ + getTicketId(): int                                     │
│ + getVehicle(): Vehicle*                                 │
│ + getSlot(): ParkingSlot*                                │
│ + getTime(): int                                         │
└──────────────────────────────────────────────────────────┘

        ┌──────────────────────────────────┐
        │        <<abstract>>              │
        │       PaymentStrategy            │
        │──────────────────────────────────│
        │ + calculateFee(hours): int = 0   │
        └────────────┬─────────────────────┘
                     │
         ┌───────────┼───────────┐
         ▼           ▼           ▼
┌──────────────┐ ┌──────────────┐ ┌──────────────┐
│ BikePayment  │ │ CarPayment   │ │ TruckPayment │
│──────────────│ │──────────────│ │──────────────│
│ fee=50/hr    │ │ fee=100/hr   │ │ fee=200/hr   │
└──────────────┘ └──────────────┘ └──────────────┘
         ▲              ▲               ▲
         └──────────────┼───────────────┘
                        │
              ┌──────────────────────┐
              │    PaymentFactory    │  <<Factory>>
              │──────────────────────│
              │ + getStrategy(type)  │
              └──────────────────────┘

┌──────────────────────────────────────────────────────────┐
│                       ParkingLot                         │
│──────────────────────────────────────────────────────────│
│ - slots: vector<ParkingSlot*>                            │
│ - tickets: map<string, Ticket*>   (key = vehicle number) │
│ - ticketId: int                                          │
│──────────────────────────────────────────────────────────│
│ + parkVehicle(Vehicle*): void                            │
│ + removeVehicle(number): void                            │
│ + generateTicket(v, slot): Ticket*                       │
│ + displaySlots(): void                                   │
│ + calculateFee(VehicleType, hours): int                  │
└──────────────────────────────────────────────────────────┘
```

---

### 🔄 Flow Diagram — Park & Remove Vehicle

```
  [ParkingLot]
      │
      ├─── parkVehicle(Vehicle* v)
      │         │
      │         ├── Scan all slots
      │         │       └── slot.isAvailable() AND slot.canParkVehicle(v)?
      │         │                 │
      │         │                 ├── YES ──► slot.parkVehicle(v)
      │         │                 │           └──► generateTicket(v, slot)
      │         │                 │                   └──► Store ticket (key: vehicle number)
      │         │                 │                        Print: "Parked at slot #X"
      │         │                 └── NO ──► check next slot
      │         └── No slot found ──► "No slots Available"
      │
      └─── removeVehicle(number)
                │
                ├── Ticket exists? ──NO──► "Vehicle not parked here"
                └── YES ──► Fetch Ticket
                              ├── Get Slot → slot.removeVehicle()
                              ├── Calculate elapsed hours
                              │       └── PaymentFactory → Strategy → calculateFee()
                              ├── Print: "Vehicle removed from slot #X"
                              ├── Print: "You have to pay ₹XXX"
                              └── Delete Ticket, erase from map
```

---

### 🅿️ Slot Assignment Rules

| Vehicle Type | Allowed Slot Types |
|---|---|
| 🏍️ BIKE | `BIKE_SPOT`, `COMPACT_SPOT` |
| 🚗 CAR | `COMPACT_SPOT`, `LARGE_SPOT` |
| 🚛 TRUCK | `LARGE_SPOT` only |

### 💰 Parking Fee Structure

| Vehicle | Rate |
|---------|------|
| 🏍️ Bike | ₹50 / hour |
| 🚗 Car | ₹100 / hour |
| 🚛 Truck | ₹200 / hour |

### 🏗️ Default Slot Distribution (for N total slots)

```
  Slot Index:  1 ─────────── N/3 ─────────── 2N/3 ─────────── N
               │  BIKE_SPOT  │  COMPACT_SPOT  │   LARGE_SPOT   │
               └─────────────┴────────────────┴────────────────┘
                  ~33%              ~33%               ~34%
```

---

---

## Design Patterns Used

| Pattern | Used In | Description |
|---------|---------|-------------|
| **Strategy** | Library, Parking | Encapsulates fee-calculation algorithms behind an interface (`FineStrategy`, `PaymentStrategy`). Algorithms are swappable at runtime. |
| **Factory** | Library, Parking | `PaymentFactory` creates the correct strategy object based on a type enum — decouples object creation from usage. |
| **Inheritance** | Parking | `Car`, `Bike`, `Truck` extend `Vehicle` — each sets its own `VehicleType` in the base constructor. |
| **Aggregation** | Movie Booking | `Show` aggregates `Movie` and `Screen`; `Booking` aggregates `User`, `Show`, and `Seat` objects. |
| **Encapsulation** | All | All class internals are `private`, accessed only through public getters/setters. |

---

## How to Compile & Run

### Prerequisites
- Any C++14 or later compiler (g++, clang++, MSVC)

### Compile

```bash
# Library Management System
g++ -std=c++14 -o library LibraryManagement.cpp

# Movie Booking System
g++ -std=c++14 -o movies MovieBookingSystem.cpp

# Parking Lot System
g++ -std=c++14 -o parking ParkingLotSystem.cpp
```

### Run

```bash
./library
./movies
./parking
```

> **Note:** The `main()` functions in Library and Movie systems are empty stubs — add your own test code to exercise the classes. The Parking system's `main()` has a working demo with 3 vehicles.

---

*Built with ❤️ using Object-Oriented C++ — demonstrating clean LLD principles.*
