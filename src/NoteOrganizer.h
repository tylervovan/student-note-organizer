#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std; 

class NoteOrganizer
{
private:
    struct Note 
    {
        string noteName; 
        string data; 

        // Using vectors so multiple files can sit at the same level
        vector <Note> children; 
    };

    Note root; // root is a note

    vector <string> currentPath; // Folder names below root. Empty at the root.

    /**
     * helper for moving one level down your tree. 
     * You give it the current note and the name you’re looking for. 
     * It looks through that note’s children vector and returns a pointer to the matching child, 
     * or nullptr if there’s no match.
     * 
     * @param current The note whose direct children will be searched.
     * @param name The name of the child to look for.
     * @return A pointer to the matching child, or nullptr if no child matches.
     */
    Note* findChild(Note& current, const string& name);

    /**
     * Removes a direct child. Erasing it also destroys all the notes under it.
     * @param parent The folder that owns the child.
     * @param name The name of the child to remove.
     */
    void destroyNote(Note& parent, const string& name);


    /**
     * Check for empty name
     * Checks that a name starts with a letter and contains no forbidden characters.
     * Check for duplicate names in the parent folder before inserting a note.
     * 
     * @param name name of interest
     * @return True if string name is valid, false otherwise
     */
    bool validName(Note& parent, const string& name);

    /**
     * 
     * @param filePath only string no / 
     * @return string with /
     */
    string filePathHelper(string filePath); 

public:
    /**
     * constructor
     */
    NoteOrganizer(); // done

    /**
     * overloaded constructor, root has data. 
     */
    NoteOrganizer(string name, string newData); // done
    
    /**
     * The root and its child vectors handle cleanup automatically.
     */
    ~NoteOrganizer();

    // essentially insert
    void newNote(); 
    
    void newNote(const string name, string newData); 
    
    void findNote(); 
    
    /**
     * Searches the whole tree and prints the path of each note with a matching name.
     * Prints a message if no note matches.
     * @param name The exact name to search for.
     */
    void search(const string& name);

    /**
     * Removes a named child of the current folder and all its descendants.
     * Throws if the current folder or the named child cannot be found.
     */
    void remove(const string& name);

    void printAllNotes();

    // Navigation starter 
    void navigation();

    /**
     *  Save notes into a single folder of choosing
     */ 
    void saveAllNotes(); 
    
};
