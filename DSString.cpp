#include "DSString.h"

/* 
 * Implement the functions defined in DSString.h. You may add more functions as needed
 * for the project. 
 *
 * Note that c-strings don's store an explicit length but use `\0` as the terminator symbol
 * but your class should store its length in a member variable. 
 * DDO NOT USE C-STRING FUNCTIONS <string.h> or <cstring>.
 */  

/*
 * This file should help you to create a minimal interface for your string class based on
 * a dynamically allocated char array. Note that c-strings use `\0` as a terminator symbol
 * but your class should store its length in a member variable. Do not use c-string functions
 * from <string.h> or <cstring> other than for conversion from a c-string.
 */
    /**
     * Make sure you implement the rule-of-three and use proper memory management.
     * To help you get started, you can implement the following:
     **/

    DSString::DSString(){
        data = new char;
        len = 0;
    }
    DSString::DSString(const char *newString){
        data = new char[0];

    } // constructor that converts a cstring
    // you can also provide  DSString(const std::string &); for std::string

    // Rule of three is needed if dynamic memory allocation is used
    DSString::DSString(const DSString &){

    }            // copy constructor
    DSString::~DSString(){

    }                           // destructor
    DSString DSString::&operator=(const DSString &rhs){
        delete[] data;
        len = rhs.len;

    } // assignment operator

    // you can also implement the move versions for the big 5 (C+11)

    size_t DSString::length() const // returns the length of the string
    {

    }

    char DSString::&operator[](size_t){

    } // returns a reference to the character at the given index

    /**
     * Overloaded operator+ which appends the string in the argument to this string
     */
    DSString DSString::operator+(const DSString &) const
    {

    }

    /**
     * Standard relational operators to compare and order your strings.
     * Feel free to add additional.
     **/
    bool DSString::operator==(const DSString &) const
    {

    }

    bool DSString::operator<(const DSString &) const
    {

    }

    /**
     * The substring method returns a new string object that contains a
     * sequence of characters from this string object.
     *
     * param start - the index of where to start
     * param numChars - the number (count) of characters to copy into
     *    the substring
     * @return a DSString object containing the requested substring
     **/
    DSString DSString::substring(size_t start, size_t numChars) const
    {

    }

    /**
     * @brief Returns a new string object with all characters in lowercase
     *
     * @return DSString
     */
    DSString DSString::toLower() const // look at the ASCII table for this!
    {

    }

    /**
     * the c_str function returns a pointer a null-terminated c-string holding the
     * contents of this object. Since data already has a `\0`
     * at the end of the string in DSString so you can just return a pointer to data.
     **/
    char DSString::*c_str() const
    {

    }

    // a conversion to std::string would also be nice: string string() const;

    /**
     * Overloaded stream insertion operator to print the contents of this
     * string to the output stream in the first argument. Remember:
     * This operator needs to be implemented outside of the class as
     * a friend because it operates on the stream and not the DSString object.
     **/
    friend std::ostream &operator<<(std::ostream &, const DSString &){

    }

    // You are free to add more functionality to the class.  For example,
    // you may want to add a find(...) function that will search for a
    // substring within a string or a function that breaks a string into words.
    // You will need a split or tokenize function.
