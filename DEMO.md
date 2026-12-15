# Restaurant Management System: Video Demo

**Student:** Truong Duy Nguyen  
**Goal:** Demonstrate waitlist → table → food → tickets → payment → table available.

## Build

Open VS Code in the repository folder, then run:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant.exe
.\restaurant.exe
```

## What to type in the running program

The numbers refer to the on-screen menus.

1. **Add a customer:** Main option `1`. Name `Alex Smith`, phone `6195550101`.
2. **Add another:** Main option `1`. Name `Taylor`, phone `6195550112`.
3. **Show waitlist and seat Alex:** Main option `2`, select customer `1`, select available table `1`.
4. **Show waitlist and seat Taylor:** Main option `2`, select customer `1` (Taylor is now first), select table `2`.
5. **Manage Alex's table:** Main option `3`, table `1`.
6. **Add food:** Table option `1`. Choose food `1` (Burger), then `2` (Pizza), then `0` to finish ordering.
7. **View Alex's tickets:** Table option `2`. The total due is `$26.00`.
8. **Pay and clear:** Table option `3`, enter `y`. The program marks the tickets paid and frees table 1.
9. **See the payment history:** Main option `4`, show all tickets labeled PAID.
10. **Review available tables:** Main option `3`. Table 1 is available, and table 2 still has Taylor seated. Enter `0` to go back.
11. **Show food menu:** Main option `5`.
12. **Optional coursework algorithms:** Main option `6` to demonstrate a restaurant route using BFS or tables sorted by insertion sort.
13. **Exit:** Main option `0`.

This is an in-memory example. No real payment is charged.
