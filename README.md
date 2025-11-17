# Terminal-browser-simulation
A simple terminal-based web browser simulation built in C, using Stacks to manage Back/Forward navigation.
This micro-project demonstrates the use of data structures, ASCII UI formatting, and basic interactivity in the console.

**-> Features**

Visit New Websites (simulated)
Back & Forward Navigation using two stacks
Home Page System
ASCII UI Browser Window
Loading Animation
Auto-Generated Page Info
Bookmark System
Clear, Menu-Driven Interface

**Data Structures Used**
Two Stacks
backStack → Stores history of previously visited pages
forwardStack → Stores pages when user presses Back

This simulates a real browser's navigation system.


**How It Works**
Visiting a new page pushes the current page onto backStack.
Pressing Back:
  Current page → forwardStack
  Top of backStack → current page
Pressing Forward reverses the above.
Visiting a bookmark resets forwardStack.

**How to Compile & Run**
Using Dev C++
  Open the .c file in Dev C++
  Press Compile & Run (F11)
  The terminal UI will launch

Using GCC
  gcc browser.c -o browser
  ./browser


 Sample Output Preview
+---------------------------------------+
|        [TERMINAL BROWSER v1.5]        |
+---------------------------------------+
| Current Page: Home                    |
+---------------------------------------+
| 1 - Visit New Page                    |
| 2 - Go Back                           |
| 3 - Go Forward                        |
| 4 - Show Current Page                 |
| 5 - Add Bookmark                      |
| 6 - View Bookmarks / Visit            |
| 7 - Exit Browser                      |
| 8 - Go Home                           |
+---------------------------------------+
Navigation: [< Back disabled] [> Forward disabled] [Home]


**Purpose**
This project is designed for:
  Data structure demonstrations
  C programming mini-projects
  Console interface practice
  Academic micro-projects

 **License**
  This project is open-source.
  Feel free to modify or extend it.
