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

NoteOrganizer::~NoteOrganizer() 
{
    destroyNote(root); // learned later that this is redundant since default can handle the destruction just fine, whatever though
}

void NoteOrganizer::destroyNote(Note& current)
{
    for (Note& child : current.children)
    {
        destroyNote(child);
    }

    current.children.clear(); // destroys vector
}



NoteOrganizer::Note* NoteOrganizer::findChild(Note& current, const string& name)
{
    for (Note& child : current.children)
    {
        if (child.noteName == name)
        {
            return &child;
        }
    }
    return nullptr;
}

string NoteOrganizer::filePathHelper(string filePath)
{
    return filePath + "/"; 
}

bool NoteOrganizer::validName(const string& name)
{
    if (name.empty() || !std::isalpha(static_cast<unsigned char>(name.front())))
    {
        return false;
    }

    const string invalidChars = "\\/:*?\"<>|"; 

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
        if (validName(noteName))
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
                newNote(std::move(noteName), std::move(data));
            }
            catch (const std::exception& e)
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
void NoteOrganizer::newNote(string name, string newData)
{
    if (!validName(name)) // check valid name
    {
        throw invalid_argument("Invalid note name.");
    }

    Note* current = &root;
    for (const string& folderName : currentPath) // Go to current path
    {
        current = findChild(*current, folderName); // returns a pointer to the matching child
        if (current == nullptr)
        {
            throw runtime_error("Folder not found: " + folderName);
        }
    }

    if (findChild(*current, name) != nullptr)
    {
        throw invalid_argument("A note named '" + name + "' already exists here.");
    }

    current->children.push_back({move(name), move(newData), {}}); // Add to children under the current note
}

// recursive O(n) search
void NoteOrganizer::search(const string& name)
{
    // uses findchild and returns file location in string of child
    return false;
}

void NoteOrganizer::remove(const string& name)
{
    // TODO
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
