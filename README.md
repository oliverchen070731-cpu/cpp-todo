# C++ Command-Line To-Do List

A simple command-line app for adding to-do items, marking them complete, and viewing them in the order they were added. The list is stored in memory and starts empty each time you run the program.

## Build and run

You need a version of Clang that supports C++17. From the project root, run:

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic c++_project1_interface.cpp -o todo
./todo
```

## Example

1. Enter `1`, then type `Read C++ notes` and press Enter. The program displays `Added successfully`.
2. Enter `2` to view the list. The first item appears as `1. [ ] Read C++ notes`.
3. Enter `3`, then enter `1` to mark the first item complete. View the list again to see `1. [x] Read C++ notes`.
4. Enter `0` to quit. The program displays `Goodbye`.

The app rejects empty items and items made up only of ordinary spaces or tabs. It trims spaces and tabs from the start and end of each item and preserves spaces within the text. Full-width spaces (`U+3000`) are treated as item text.

## Completion behavior

New items start incomplete. Choose menu option 3 and enter an item number from 1 to the list size. Spaces and tabs around the number are trimmed, and leading zeros are accepted. Invalid numbers return you to the menu without changing any items. Marking an already completed item displays a message and preserves its status. Duplicate titles are separate items selected by number.

Completion preserves item order and titles. An empty list returns directly to the menu. Ending input at any prompt exits normally. Items and their completion states are kept only for the current run.
