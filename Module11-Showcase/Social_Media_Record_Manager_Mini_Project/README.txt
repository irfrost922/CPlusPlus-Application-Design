SOCIAL MEDIA DATASET RECORD MANAGER

Files required to compile:
  main.cpp
  DatasetRecord.cpp / DatasetRecord.h
  RecordManager.cpp / RecordManager.h
  User.cpp / User.h
  Validation.cpp / Validation.h
  records.txt

Compile on Windows with MinGW g++:
  g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp DatasetRecord.cpp RecordManager.cpp User.cpp Validation.cpp -o record_manager.exe

Run:
  .\record_manager.exe records.txt

The program loads records from records.txt, places them into a dynamically
allocated sorted array, and supports display, binary search, average
calculation, pointer access, and data-size display. Admin users may add,
delete, and save records. Regular users have read-only access. Interactive
validation rejects empty usernames and platform names, malformed participant
IDs, invalid menu choices, and daily-hour values outside 0 through 24. The
program explains each error and continues prompting until valid input is given.

Performance feature:
  Menu option 9 produces a fast dataset summary. It calculates total and
  average usage, finds the highest-usage record, and counts platforms using
  one main pass through the dynamically allocated record array. Its running
  time grows linearly with the number of records: O(n).

AI/C++ research:
  See AI_CPP_RESEARCH.txt for the researched system and an explanation of
  what C++ contributes.

Mini-project documentation:
  See MODULES_USED.txt for the required checklist and an explanation of each
  source module. PRESENTATION_LINK.txt contains the editable nine-slide deck.
