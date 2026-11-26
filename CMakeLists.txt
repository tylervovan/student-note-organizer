cmake_minimum_required(VERSION 3.10.0)
project(student-note-organizer VERSION 0.1.0 LANGUAGES C CXX)

add_executable(student-note-organizer
    src/main.cpp
    src/NoteOrganizer.cpp
)
target_compile_features(student-note-organizer PRIVATE cxx_std_17)

