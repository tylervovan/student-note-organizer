/*
 Name: Tyler Vovan
 Course: CMPR-131 - Fall 2026
 Date: Nov 25, 2026
 Assignment: Group Project
 Project Title: Note Organizer

 Collaboration:
 Arron, Dmytry

 Resources/AI Tools Used:
 Tyler:
    ChatGPT: 
        understanding vector library
            learned default constructor will delete the vector just fine 
*/

#include "NoteOrganizer.h"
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
    bool startsWithLetter = (firstChar >= 'A' && firstChar <= 'Z') || (firstChar >= 'a' && firstChar <= 'z');
    if (!startsWithLetter)
    {
        return false;
    }
    
    // checking for invalid characters
    string invalidChars = "\\/:*?\"<>|"; 
    for (char ch : name)
    {
        if (ch >= '\0' && ch < ' ') // \0 is null character
        {
            return false;
        }
        for (char invalid : invalidChars)
        {
            if (ch == invalid)
            {
                return false; 
            }
        }
    }

    return findChild(parent, name) == nullptr;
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
        cerr << "Use a unique note name that starts with a letter and avoids forbidden characters.\n";
    }

    string data;
    if (readNoteBody(data))
    {
        try
        {
            newNote(std::move(noteName), std::move(data));
            }
            catch (const exception& e)
            {
                cerr << e.what() << '\n';
            }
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

    current.childNotes.push_back({name, std::move(newData), {}});
}

NoteOrganizer::Note* NoteOrganizer::lookUpNote()
{
    string name;
    cout << "Enter note name: ";
    if (!getline(cin, name))
    {
        return nullptr;
    }

    Note* note = findChild(currentFolder(), name);
    if (note == nullptr)
    {
        cerr << "No note named '" << name << "' in the current folder.\n";
    }
    return note;
}

void NoteOrganizer::findNote()
{
    Note* note = lookUpNote();
    if (note != nullptr)
    {
        cout << note->data << '\n';
    }
}

void NoteOrganizer::editNote()
{
    Note* note = lookUpNote();
    if (note == nullptr)
    {
        return;
    }

    string data;
    if (readNoteBody(data))
    {
        note->data = std::move(data);
    }
}

// recursive O(n) search
void NoteOrganizer::search(const string& targetName)
{
    vector<string> path;
    if (!searchTree(root, targetName, path)) // search tree is a helper
    {
        cout << "No note named '" << targetName << "' was found.\n";
    }
}

bool NoteOrganizer::searchTree(const Note& current, const string& targetName, vector<string>& path) const
{
    bool found = current.noteName == targetName;
    if (found) // recursion end condition
    {
        if (path.empty())
        {
            cout << '/';
        }
        for (const string& name : path)
        {
            cout << '/' << name;
        }
        cout << '\n';
    }

    for (const Note& child : current.childNotes) 
    {
        path.push_back(child.noteName); 
        if (searchTree(child, targetName, path)) 
        {
            found = true;
        }
        path.pop_back();
    }
    return found;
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


// Navigation starter 
void NoteOrganizer::navigation()
{
    // menu
    cout << endl; // TODO

    // navigation helper
}

void NoteOrganizer::navHelper()
{
    // switch statement for controls;
}

/**
 *  Save notes into a single folder of choosing
 */ 
void NoteOrganizer::saveAllNotes()
{
    // TODO
}
