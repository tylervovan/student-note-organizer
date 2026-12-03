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

#pragma once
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
     * Helper for currentFolder(), validName(), and lookUpNote().
     * You give it the current note and the name you’re looking for. 
     * It looks through that note's childNotes vector and returns a pointer to the matching note,
     * or nullptr if there's no match.
     * 
     * @param current The note whose child notes will be searched.
     * @param name The name of the child note to look for.
     * @return A pointer to the matching note, or nullptr if there is no match.
     * @author Tyler Vovan
     */
    Note* findChild(Note& current, const string& name);

    /**
     * Helper for search().
     * Checks this note, then searches its child notes and prints the path for every match.
     * Adds each child note's name to the path before searching it and takes it off on return.
     * @param current The note being checked.
     * @param targetName The exact name to look for.
     * @param path The names from just below the root through current. Empty at the root.
     * @return True if current or any of its descendants match, false otherwise.
     * @author Tyler Vovan
     */
    bool searchHelper(const Note& current, const string& targetName, vector<string>& path) const;

    /**
     * Helper for newNote(), newNoteHelper(), lookUpNote(), remove(), and navHelper().
     * Follows currentPath from the root. Throws if a folder on the path is missing.
     * @return A reference to the current folder, or the root when the path is empty.
     * @author Tyler Vovan
     */
    Note& currentFolder();

    /**
     * Helper for viewNote(), editNote(), and navHelper().
     * Asks for a note name and looks it up in the current folder.
     * @return A pointer to the note, or nullptr if input ends or there is no match.
     * @author Tyler Vovan
     */
    Note* lookUpNote();

    /**
     * Helper for newNote() and editNote().
     * Gets whole paragraph until user types /q + enter for data
     * @param data The string to append the note text to.
     * @return True when the user types /q on its own line, false if input ends first.
     * @author Tyler Vovan
     */
    bool askNoteData(string& data);

    /**
     * Helper for remove().
     * Erases a child note from childNotes and destroys all notes under it.
     * @param parent The folder that contains the child note.
     * @param name The name of the child note to remove.
     * @author Tyler Vovan
     */
    void removeHelper(Note& parent, const string& name);


    /**
     * Helper for newNote(). 
     * Check for empty name
     * Checks that a name starts with a letter and contains no forbidden characters.
     * Check for duplicate names in the parent folder before inserting a note.
     * 
     * @param parent The folder used to check for duplicate names.
     * @param name The proposed note name.
     * @return True if string name is valid, false otherwise
     * @author Tyler Vovan
     */
    bool validName(Note& parent, const string& name);

    /**
     * Helper for newNote().
     * Adds a note with the given name and text to the current folder.
     * @param name The name of the note to add.
     * @param newData The text to store in the note.
     * @throws invalid_argument If the name is invalid or already used in this folder.
     * @throws runtime_error If the current folder cannot be found.
     * @author Tyler Vovan
     */
    void newNoteHelper(const string name, string newData);

    /**
     * Helper for navigation().
     * Runs the selected menu action.
     * @param choice The menu option entered by the user.
     * @author Arron Shen
     */
    void navHelper(char choice);

    /**
     * Helper for saveAll().
     * Writes the in-memory tree to the notes/ folder and removes stale files on disk.
     * @author Dmytro Vorobiov
     */
    void saveAllHelper();

public:
    /**
     * constructor
     * @author Tyler Vovan
     */
    NoteOrganizer(); 

    /**
     * overloaded constructor, root has data. 
     * @author Tyler Vovan
     */
    NoteOrganizer(string name, string newData); 
    
    /**
     * The root and its childNotes vectors handle cleanup automatically.
     * @author Tyler Vovan
     */
    ~NoteOrganizer();

    /**
     * Creates a new note at your current location
     * @author Tyler Vovan
     */
    void newNote(); 
    
    /**
     * Shows the text of a note in the current folder.
     * @author Tyler Vovan
     */
    void viewNote();

    /**
     * Replaces the text of a note in the current folder.
     * @author Tyler Vovan
     */
    void editNote();
    
    /**
     * Searches the whole tree and prints the path of each note with a matching name.
     * Prints a message if no note matches.
     * @param name The exact name to search for.
     * @author Tyler Vovan
     */
    void search(const string& name);

    /**
     * Removes a child note from the current folder, along with everything under that note.
     * Prints an error if the current folder or the child note cannot be found.
     * @param name Note name to remove
     * @author Tyler Vovan
     */
    void remove(const string& name);

    /**
     * Saves every note in memory to the notes/ folder (menu option 9).
     * @author Dmytro Vorobiov
     */
    void saveAll();

    /**
     * Shows the current path and runs the menu until the user quits.
     * @author Arron Shen
     */
    void navigation();
};
