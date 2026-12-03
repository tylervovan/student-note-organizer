/*
 Names: Tyler Vovan, Arron Shen, Dmytro Vorobiov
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
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iterator>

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


// Starts the text-based menu that the user interacts with.
void NoteOrganizer::navigation()
{
    // Stores the complete menu option typed by the user.
    string choice;

    // Repeats the menu until the user chooses 0 or input ends.
    while (true)
    {
        // Begins the current-location display.
        cout << "\nCurrent folder ";

        // An empty path means the user is at the root, or starting, folder.
        if (currentPath.empty())
        {
            // Displays only a slash for the root folder.
            cout << "/";
        }

        // Goes through every folder name in the user's current path.
        for (const string& name : currentPath)
        {
            // Adds each folder name to the displayed path.
            cout << "/" << name;
        }

        // Displays the available menu options.
        cout << "\n1. List notes   2. Open note   3. Go back\n"
             << "4. New note     5. View note   6. Edit note\n"
             << "7. Search       8. Remove      9. Save all\n"
             << "0. Quit\n"
             << "Choose an option: ";

        // Reads the user's whole answer, including any spaces.
        // If input ends or the answer is 0, the menu closes.
        if (!getline(cin, choice) || choice == "0")
        {
            // This is where the group could save everything before quitting.
            // saveToFiles();

            // Leaves navigation() and returns to main().
            return;
        }

        // A valid menu answer must contain exactly one character.
        if (choice.size() == 1)
        {
            // Sends that character to the function that performs the action.
            navHelper(choice.front());
        }
        else
        {
            // Handles answers such as "10" or "hello".
            cerr << "Choose a number from 0 to 9.\n";
        }
    }
}

// Performs the action connected to the user's menu choice.
void NoteOrganizer::navHelper(char choice)
{
    // Selects the matching case based on the entered character.
    switch (choice)
    {
        // Option 1 lists every child note in the current folder.
        case '1':
        {
            // Gets the note that represents the current folder.
            const Note& folder = currentFolder();

            // Checks whether this folder contains any child notes.
            if (folder.childNotes.empty())
            {
                // Explains why no note names will be displayed.
                cout << "No notes in this folder.\n";
            }

            // Visits each child note one at a time.
            for (const Note& note : folder.childNotes)
            {
                // Displays the current child note's name.
                cout << note.noteName << '\n';
            }

            // Ends option 1 and returns to the menu.
            break;
        }

        // Option 2 opens a note so it becomes the current folder.
        case '2':
        {
            // Asks for a name and finds the matching note.
            // The pointer gives us access to that note's location.
            Note* note = lookUpNote();

            // nullptr means no matching note was found.
            if (note != nullptr)
            {
                // Adds the opened note's name to the current path.
                currentPath.push_back(note->noteName);
            }

            // Ends option 2 and returns to the menu.
            break;
        }

        // Option 3 moves back to the previous folder.
        case '3':
        {
            // The user cannot go back when already at the root.
            if (currentPath.empty())
            {
                cout << "Already at the root.\n";
            }
            else
            {
                // Removes the last folder name, moving back one level.
                currentPath.pop_back();
            }

            // Ends option 3 and returns to the menu.
            break;
        }

        // Option 4 creates a new child note in the current folder.
        case '4':
        {
            // Uses Tyler's existing function to read and add the note.
            newNote();

            // The group could add a file-saving call here later.
            // saveToFiles();

            break;
        }

        // Option 5 displays the text stored inside a note.
        case '5':
        {
            // Uses the existing function to find and print the note.
            viewNote();
            break;
        }

        // Option 6 replaces the text inside an existing note.
        case '6':
        {
            // Uses the existing function to find and edit the note.
            editNote();

            // The group could save the edited text here later.
            // saveToFiles();

            break;
        }

        // Options 7 and 8 both need a note name before running.
        case '7':
        case '8':
        {
            // Stores the name that the user wants to search for or remove.
            string name;

            // Asks the user for that name.
            cout << "Enter note name: ";

            // Reads the complete name, including spaces.
            if (getline(cin, name))
            {
                // Option 7 searches the entire tree for matching names.
                if (choice == '7')
                {
                    search(name);
                }
                else
                {
                    // Option 8 removes the matching child note.
                    remove(name);

                    // The group could save the removal here later.
                    // saveToFiles();
                }
            }

            break;
        }

        case '9':
        {
            saveAll();
            break;
        }

        // Runs when the single character is not a valid menu option.
        default:
        {
            cerr << "Choose a number from 0 to 9.\n";
            break;
        }
    }
}
// POTENTIAL to save into a filesystem, maybe implement below. 

void NoteOrganizer::saveAll()
{
    saveAllHelper();
}

void NoteOrganizer::saveAllHelper()
{
    // TODO (Dmytro): sync root tree to notes/ on disk; delete files not in the tree.
    cout << "Save all is not implemented yet.\n";
}


// ============================================================
// FileStorage - saves notes as real .txt files on disk
// Author: Dmytro Vorobiov
// Needs C++17 (g++ -std=c++17).
// Add these includes at the TOP of NoteOrganizer.cpp (if missing):
//   #include <algorithm>
//   #include <filesystem>
//   #include <fstream>
//   #include <iterator>
//   #include <string>
//   #include <vector>
// ============================================================
//
//namespace fs = std::filesystem;
//
//class FileStorage {
//private:
//    fs::path root;  // every folder and note lives inside this folder
//
//    // Folder path must be relative to root and must not have "." or "..".
//    bool validFolder(const std::string& folder) const {
//        fs::path path(folder);
//        if (path.is_absolute()) return false;
//        for (const auto& part : path)
//            if (part == "." || part == "..") return false;
//        return true;
//    }
//
//    // Note name must be one plain name (no slashes).
//    bool validName(const std::string& name) const {
//        return !name.empty() && name != "." && name != ".." &&
//               name.find('/') == std::string::npos &&
//               name.find('\\') == std::string::npos;
//    }
//
//public:
//    FileStorage(const std::string& rootFolder) : root(rootFolder) {
//        fs::create_directories(root);
//    }
//
//    // All functions return false if the action cannot be done.
//    // Folder paths are relative to root. An empty folder means root itself.
//
//    bool createFolder(const std::string& folder) {
//        if (folder.empty() || !validFolder(folder)) return false;
//        try { return fs::create_directory(root / folder); }
//        catch (const fs::filesystem_error&) { return false; }
//    }
//
//    // deleteContents = true also deletes the notes and folders inside.
//    bool deleteFolder(const std::string& folder, bool deleteContents = false) {
//        if (folder.empty() || !validFolder(folder)) return false;
//        try {
//            fs::path path = root / folder;
//            if (!fs::is_directory(path)) return false;
//            if (deleteContents) return fs::remove_all(path) > 0;
//            return fs::is_empty(path) && fs::remove(path);  // only if empty
//        } catch (const fs::filesystem_error&) { return false; }
//    }
//
//    // edit = true changes an existing note. Otherwise a new note is made.
//    bool saveNote(const std::string& folder, const std::string& name,
//                  const std::string& text, bool edit = false) {
//        if (!validFolder(folder) || !validName(name)) return false;
//        try {
//            fs::path file = root / folder / (name + ".txt");
//            if (!fs::is_directory(root / folder)) return false;
//            if (edit != fs::is_regular_file(file)) return false;
//            // (edit needs an existing note, new note needs a free name)
//            std::ofstream output(file);
//            output << text;
//            output.close();
//            return !output.fail();
//        } catch (const fs::filesystem_error&) { return false; }
//    }
//
//    // Easy "save to file": makes the folder if needed, then creates the
//    // note or replaces its text.
//    bool saveToFile(const std::string& folder, const std::string& name,
//                    const std::string& text) {
//        if (!validFolder(folder) || !validName(name)) return false;
//        try {
//            fs::create_directories(root / folder);
//            bool exists = fs::is_regular_file(root / folder / (name + ".txt"));
//            return saveNote(folder, name, text, exists);
//        } catch (const fs::filesystem_error&) { return false; }
//    }
//
//    bool readNote(const std::string& folder, const std::string& name,
//                  std::string& text) const {
//        if (!validFolder(folder) || !validName(name)) return false;
//        try {
//            fs::path file = root / folder / (name + ".txt");
//            if (!fs::is_regular_file(file)) return false;
//            std::ifstream input(file);
//            if (!input) return false;
//            text.assign(std::istreambuf_iterator<char>(input),
//                        std::istreambuf_iterator<char>());
//            return true;
//        } catch (const fs::filesystem_error&) { return false; }
//    }
//
//    bool deleteNote(const std::string& folder, const std::string& name) {
//        if (!validFolder(folder) || !validName(name)) return false;
//        try {
//            fs::path file = root / folder / (name + ".txt");
//            return fs::is_regular_file(file) && fs::remove(file);
//        } catch (const fs::filesystem_error&) { return false; }
//    }
//
//    // Gives two lists: folder names and note names, both sorted A to Z.
//    bool listFolder(const std::string& folder, std::vector<std::string>& folders,
//                    std::vector<std::string>& notes) const {
//        if (!validFolder(folder)) return false;
//        try {
//            fs::path directory = root / folder;
//            if (!fs::is_directory(directory)) return false;
//            folders.clear();
//            notes.clear();
//            for (const auto& entry : fs::directory_iterator(directory)) {
//                if (entry.is_directory())
//                    folders.push_back(entry.path().filename().string());
//                else if (entry.is_regular_file() && entry.path().extension() == ".txt")
//                    notes.push_back(entry.path().stem().string());
//            }
//            // directory_iterator order is not always the same, so sort.
//            std::sort(folders.begin(), folders.end());
//            std::sort(notes.begin(), notes.end());
//            return true;
//        } catch (const fs::filesystem_error&) { return false; }
//    }
//};
//
// ================= end of FileStorage =======================
