/*
 Name: Tyler Vovan
 Course: CMPR-131 - Fall 2026
 Date: Nov 25, 2026
 Assignment: Group Project
 Project Title: Note Organizer

 Collaboration:
 Arron, Dmytry

 Resources/AI Tools Used:
 Canvas class modules
 ChatGPT: 
    understanding vector library
        learned default constructor will delete the vector just fine 
*/

#include "NoteOrganizer.h"
#include <cctype>
#include <stdexcept>
#include <utility>

// default constructor
NoteOrganizer::NoteOrganizer() : root{"Default Note", "NOTHING IN HERE!!!", {}}
{
}

// overloaded constructor
NoteOrganizer::NoteOrganizer(string name, string newData) : root{name, newData, {}}
{
}

NoteOrganizer::~NoteOrganizer() = default;

NoteOrganizer::Note* NoteOrganizer::findChild(Note& current, const string& name)
{
    for (Note& child : current.childNotes)
    {
        if (child.noteName == name)
        {
            return &child;
        }
    }
    return nullptr;
}

NoteOrganizer::Note& NoteOrganizer::currentFolder()
{
    Note* current = &root;
    for (const string& folderName : currentPath)
    {
        current = findChild(*current, folderName);
        if (current == nullptr)
        {
            throw runtime_error("Folder not found: " + folderName);
        }
    }
    return *current;
}

string NoteOrganizer::filePathHelper(string filePath)
{
    return filePath + "/"; 
}

bool NoteOrganizer::validName(Note& parent, const string& name)
{
    // name can't be empty
    if (name.empty())
    {
        return false;
    }

    // first char has to be a letter
    char firstChar = name.front();
    if (!(firstChar >= 'A' && firstChar <= 'Z') || (firstChar >= 'a' && firstChar <= 'z'))
    {
        return false;
    }
    
    // checking for invalid characters
    string invalidChars = "\\/:*?\"<>|"; 
    for (char ch : name)
    {
        for (char invalid : invalidChars)
        {
            if (ch == invalid)
            {
                return false; 
            }
        }
    }

    // checking for duplicates
    for (Note& child : parent.childNotes)
    {
        if (child.noteName == name)
        {
            return false; 
        }
    }
    return true;
}


// ask for note name, then run the overloaded one
void NoteOrganizer::newNote()
{
    // Enter note name 
    string noteName;
    while (true)
    {
        cout << "Enter note name: ";
        if (!getline(cin, noteName))
        {
            return;
        }
        if (validName(currentFolder(), noteName))
        {
            break;
        }
        cerr << "Invalid note name. Start with a letter and avoid forbidden characters.\n";
    }

    // Enter note
    string data;
    string line;
    cout << "Enter your note. Type /q on its own line to finish.\n";
    while (getline(cin, line)) // keeps going until "/q" + newLine
    {
        if (line == "/q")
        {
            try
            {
                newNote(move(noteName), move(data)); // note move writes to the param. 
            }
            catch (const exception& e)
            {
                cerr << e.what() << '\n';
            }
            return;
        }
        data += line;
        data += '\n';
    }
}

// creating a new note
void NoteOrganizer::newNote(const string name, string newData)
{
    Note& current = currentFolder();
    if (!validName(current, name)) // check valid name
    {
        throw invalid_argument("Invalid note name.");
    }

    if (findChild(current, name) != nullptr)
    {
        throw invalid_argument("A note named '" + name + "' already exists here.");
    }

    current.childNotes.push_back({move(name), move(newData), {}});
}

// recursive O(n) search
void NoteOrganizer::search(const string& name)
{
    // uses findchild and returns file location in string of child
    return false;
}

void NoteOrganizer::remove(const string& name)
{
    try
    {
        destroyNote(currentFolder(), name);
    }
    catch(const exception& e)
    {
        cerr << e.what() << '\n';
    }
}

void NoteOrganizer::destroyNote(Note& parent, const string& name)
{
    for (int i = 0; i < parent.childNotes.size(); i++)
    {
        if (parent.childNotes[i].noteName == name)
        {
            parent.childNotes.erase(parent.childNotes.begin() + i);
            return;
        }
    }

    throw invalid_argument("No note named '" + name + "' in the current folder.");
}


void NoteOrganizer::printAllNotes()
{
    // TODO
}

// Navigation starter 
void NoteOrganizer::navigation()
{
    // TODO
}

/**
 *  Save notes into a single folder of choosing
 */ 
void NoteOrganizer::saveAllNotes()
{
    // TODO
}
