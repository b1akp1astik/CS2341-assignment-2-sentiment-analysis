/*
 * This file should help you to create a minimal interface for your string class based on
 * a dynamically allocated char array. Note that c-strings use `\0` as a terminator symbol
 * but your class should store its length in a member variable. Do not use c-string functions
 * from <string.h> or <cstring> other than for conversion from a c-string.
 */

#ifndef DSSTRING_H
#define DSSTRING_H

#include <iostream>

class DSString
{

private:
    char *data;            // a pointer to a character array containing the string with a `\0` terminator
    size_t len;            // the length of the string (without the terminator)
    size_t tokenIndex = 0; // index used for repeated calls to tokenize function to remember position

public:
    DSString();                    // default constructor
    DSString(const char *);        // constructor that converts a cstring
    DSString(const char);          // constructor that converts a char
    DSString(const std::string &); // constructor that converts std::string

    // Rule of three is needed if dynamic memory allocation is used
    DSString(const DSString &);            // copy constructor
    ~DSString();                           // destructor
    DSString &operator=(const DSString &); // = assignment operator

    size_t length() const; // returns the length of the string

    char &operator[](size_t); // returns a reference to the character at the given index

    /**
     * Overloaded operator+ which appends the string in the argument to this string
     */
    DSString operator+(const DSString &) const;

    DSString& operator+=(const DSString &);

    // operator == overide for comparison
    bool operator==(const DSString &) const;
    // operator != overide for comparison
    bool operator!=(const DSString &) const;
    // operator != overide for comparing char arrrays
    bool operator!=(const char *) const;
    // operator < overide for compare
    bool operator<(const DSString &) const;

    /**
     * The substring method returns a new string object that contains a
     * sequence of characters from this string object.
     *
     * param start - the index of where to start
     * param numChars - the number (count) of characters to copy into
     *    the substring
     * @return a DSString object containing the requested substring
     **/
    DSString substring(size_t start, size_t numChars) const;

    /**
     * @brief Returns a new string object with all characters in lowercase
     *
     * @return DSString
     */
    DSString toLower() const;

    DSString stripRepeatChars() const;

    /**
     * the c_str function returns a pointer a null-terminated c-string holding the
     * contents of this object. Since data already has a `\0`
     * at the end of the string in DSString so you can just return a pointer to data.
     **/
    char *c_str() const;

    // a conversion to std::string;
    std::string string() const;

    /**
     * Overloaded stream insertion operator to print the contents of this
     * string to the output stream in the first argument. Remember:
     * This operator needs to be implemented outside of the class as
     * a friend because it operates on the stream and not the DSString object.
     **/
    friend std::ostream &operator<<(std::ostream &, const DSString &);

    /// @brief searches dsstring for substring passed
    /// @param DSString to find
    /// @param size_t of index to start search
    /// @return size_t of index found
    size_t find(DSString, size_t);
    /// @brief dsstring of delimiter and parses string up to that point, resumes at next index on subsequent calls, O(n*m) complexity
    /// @param  DSString for delimiter to search for
    /// @return the new parsed DSString
    DSString tokenize(DSString);
};

#endif
