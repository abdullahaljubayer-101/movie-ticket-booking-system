# 🎬 Movie Ticket Booking System

<p>
  <img alt="C" src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white">
  <img alt="Terminal app" src="https://img.shields.io/badge/terminal_app-4A4A55?style=for-the-badge">
  <img alt="License: MIT" src="https://img.shields.io/badge/license-MIT-3FB950?style=for-the-badge">
</p>

A tiny ticket counter in the terminal. Pick a movie, choose a free seat and get your ticket. 🍿

I built it in C in 2023 to get comfortable with 2D arrays, which hold the seat map.

### 🔗 [Try the live demo](https://abdullahaljubayer-101.github.io/movie-ticket-booking-system/)

It runs in your browser, nothing to install. Type `2` to buy a ticket.

## 📸 Screenshots

| Buy a ticket | Booked seats show as `XX` |
| --- | --- |
| ![Buying a ticket](screenshots/ticket.png) | ![Seat map with booked seats](screenshots/seat-map.png) |

## ✨ What it does

- 🎞️ Shows 3 movies: *Avengers: Infinity War*, *Captain Marvel* and *Spider-Man: Homecoming*
- 💺 Shows 25 seats for each movie, from `A1` to `E5`
- 🚫 Never sells the same seat twice
- 🎟️ Prints a ticket with your name, phone number, movie and seat

## 🚀 Run it on your computer

You need a C compiler like GCC.

```bash
git clone https://github.com/abdullahaljubayer-101/movie-ticket-booking-system.git
cd movie-ticket-booking-system
gcc src/main.c -o movie
./movie
```

> 📝 Bookings live in memory, so all seats are free again when you restart the program.

## 📂 What's inside

```text
movie-ticket-booking-system/
├── src/main.c     # the whole program
├── web/           # puts the same program on a web page
└── screenshots/
```

## 🧠 What I practiced

- An array of structs with a 2D array inside each one
- Turning a seat like `B3` into a row and a column
- Keeping track of bookings while the program runs

## 📄 License

[MIT](LICENSE). You are free to use, change and share this code.

---

Made by **Abdullah Al Jubayer** · [GitHub](https://github.com/abdullahaljubayer-101) · [Portfolio](https://abdullahaljubayer.com)
