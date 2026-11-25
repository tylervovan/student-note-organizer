#pragma once
#include <iostream>
#include <string>
using namespace std; 

class NoteOrganizer
{
private:
    struct Note
    {
        String data; 
        String noteName; 
        Note* left;
        Note* right; 
    }

    Note* root; 

public:
    // constructor
    NoteOrganizer();
    
    // copy constructor

    // destructor
    ~NoteOrganizer();

    // essentially insert
    void newNote(); 
    
    void findNote(); 
    
    bool search(int name); 

    void remove(int name);

    void printAllNotes();

    /**
     *  Save notes into a single folder of choosing
     */ 
    void saveAllNotes(); 
};