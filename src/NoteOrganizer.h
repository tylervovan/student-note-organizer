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

        // Each note can hold multiple child notes.
        vector <Note> childNotes; 
    };

    Note root; // root is a note

    vector <string> currentPath; // Folder names below root. Empty at the root.

    /**
     * helper for moving one level down your tree. 
     * You give it the current note and the name you’re looking for. 
     * It looks through that note's childNotes vector and returns a pointer to the matching note,
     * or nullptr if there's no match.
     * 
     * @param current The note whose child notes will be searched.
     * @param name The name of the child note to look for.
     * @return A pointer to the matching note, or nullptr if there is no match.
     */
    Note* findChild(Note& current, const string& name);

    /**
     * Checks this note, then searches its child notes and prints the path for every match.
     * Adds each child note's name to the path before searching it and takes it off on return.
     * @param current The note being checked.
     * @param targetName The exact name to look for.
     * @param path The names from just below the root through current. Empty at the root.
     * @return True if current or any of its descendants match, false otherwise.
     */
    bool searchTree(const Note& current, const string& targetName, vector<string>& path) const;

    Note& currentFolder();

    /**
     * Helper for remove
     * Erases a child note from childNotes and destroys all notes under it.
     * @param parent The folder that contains the child note.
     * @param name The name of the child note to remove.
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
     */
    void navHelper(); 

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
     * The root and its childNotes vectors handle cleanup automatically.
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
     * Removes a child note from the current folder, along with everything under that note.
     * Prints an error if the current folder or the child note cannot be found.
     */
    void remove(const string& name);

    // Navigation starter 
    void navigation();

    /**
     *  Save notes into a single folder of choosing
     */ 
    void saveAllNotes(); 
    
};
