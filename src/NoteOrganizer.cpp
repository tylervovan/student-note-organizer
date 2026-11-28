/*
 Names: Tyler Vovan
 Course: CMPR-131 - Fall 2026
 Date: Nov 25, 2026
 Assignment: Group Project
 Project Title: Note Organizer

 Resources/AI Tools Used:
 Tyler:
    ChatGPT: 
        understanding vector library
            learned default constructor will delete the vector just fine 
*/

#include "NoteOrganizer.h"
#include <iostream>
#include <stdexcept>
#include <utility>

NoteOrganizer::NoteOrganizer() : root{"Default Note", "NOTHING IN HERE!!!", {}}
{
}

NoteOrganizer::NoteOrganizer(string name, string newData) : root{name, newData, {}}
{
}

NoteOrganizer::~NoteOrganizer() = default; // default works here since its just vectors and struct. 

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

bool NoteOrganizer::validName(Note& current, const string& name)
{
    // 3 rules:
    // name can't be empty
    // first char has to be a letter
    // cant have invalid characters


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

    return findChild(current, name) == nullptr;
}

bool NoteOrganizer::askNoteData(string& data)
{
    string line;
    cout << "Enter your note. Type /q on its own line to finish.\n";
    while (getline(cin, line)) // gets whole paragraph if need be until /q + enter
    {
        if (line == "/q")
        {
            return true;
        }
        data += line;
        data += '\n';
    }
    return false;
}

void NoteOrganizer::newNote()
{
    // Read the name and text, then add the note.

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
    if (askNoteData(data)) // populates data
    {
        try
        {
            newNoteHelper(std::move(noteName), std::move(data)); // Creates the new note
        }
        catch (const exception& e)
        {
            cerr << e.what() << '\n';
        }
    }
}

void NoteOrganizer::newNoteHelper(const string name, string newData)
{
    // creates the new note

    Note& current = currentFolder();
    if (!validName(current, name)) // check valid name
    {
        throw invalid_argument("Invalid note name.");
    }

    current.childNotes.push_back({name, std::move(newData), {}}); // adding note to childnote vector
}

NoteOrganizer::Note* NoteOrganizer::lookUpNote()
{
    // gets note name, looks it up, returns a pointer to the note for viewNote and editNote to use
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

void NoteOrganizer::viewNote()
{
    // look up the note then cout the data
    Note* note = lookUpNote();
    if (note != nullptr)
    {
        cout << note->data << '\n';
    }
}

void NoteOrganizer::editNote()
{
    // look up the note, then edit the data if it exists
    Note* note = lookUpNote();
    if (note == nullptr)
    {
        return;
    }

    string data;
    if (askNoteData(data)) // populates data
    {
        note->data = std::move(data);
    }
}

void NoteOrganizer::search(const string& targetName)
{
    // Game plan: Depth first search through the tree. Add each child to the path before searching it and remove it when returning.
    // Print the path for every note with a name match.

    vector<string> path;
    if (!searchHelper(root, targetName, path)) // search tree is a helper
    {
        cout << "No note named '" << targetName << "' was found.\n";
    }
}

bool NoteOrganizer::searchHelper(const Note& current, const string& targetName, vector<string>& path) const
{
    // private helper for search that does the actual searching 

    bool found = current.noteName == targetName;
    if (found) // recursion end condition
    {
        // Path formation. 
        // Example output: 
        // {"School", "Data Structures", "Week_4"} prints /School/Data Structures/Week_4.
        // An empty path prints / for the root.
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

    // Traverses through each child of each node, RECURSIVELY, and runs the found condition if the name matches at all
    // Keeps track of where it is using path. 
    for (const Note& child : current.childNotes)  
    {
        path.push_back(child.noteName); 
        if (searchHelper(child, targetName, path)) 
        {
            found = true;
        }
        path.pop_back();
    }
    return found;
}

void NoteOrganizer::remove(const string& name)
{
    // chose to remove note + children of the name specified in the current folder. 
    
    try
    {
        removeHelper(currentFolder(), name);
    }
    catch(const exception& e)
    {
        cerr << e.what() << '\n';
    }
}

void NoteOrganizer::removeHelper(Note& current, const string& name)
{
    // This doesn't need recursion since C++ handles the destruction using erase. 
    // Erasing each childnode of the name. If no name, just throw invalid arguement. 
    
    for (int i = 0; i < current.childNotes.size(); i++) 
    {
        if (current.childNotes[i].noteName == name)
        {
            current.childNotes.erase(current.childNotes.begin() + i);
            return;
        }
    }

    throw invalid_argument("No note named '" + name + "' in the current folder.");
}


void NoteOrganizer::navigation()
{
    // Navigation starter
    // menu
    cout << endl; // TODO

    // navigation helper
}

void NoteOrganizer::navHelper(char choice)
{
    // switch statement for controls;
}

// POTENTIAL to save into a filesystem, maybe implement below. 
