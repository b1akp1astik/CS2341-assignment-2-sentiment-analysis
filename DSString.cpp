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

     * Make sure you implement the rule-of-three and use proper memory management.
     * To help you get started, you can implement the following:
     **/

DSString::DSString()
    : data{nullptr}, len{0}
{
}

DSString::DSString(const char *newString)
    : data{nullptr}, len{0}
{
    while (newString[len] != '\0')
    {
        len++;
    }
    data = new char[len + 1];
    for (size_t i = 0; i < len; i++)
    {
        data[i] = newString[i];
    }
    data[len] = '\0';

} // constructor that converts a cstring
// you can also provide  DSString(const std::string &); for std::string
DSString::DSString(const std::string &standString)
    : len{0}, data{nullptr}
{
    while (standString[len] != '\0')
    {
        len++;
    }
    data = new char[len + 1];
    for (size_t i = 0; i < len; i++)
    {
        data[i] = standString[i];
    }
    data[len] = '\0';
}

// Rule of three is needed if dynamic memory allocation is used
DSString::DSString(const DSString &rhs)
    : len{rhs.len}, data{nullptr}
{
    data = new char[len + 1];
    for (size_t i = 0; i < len; i++)
    {
        data[i] = rhs.data[i];
    }
    data[len] = '\0';

} // copy constructor
DSString::~DSString()
{
    delete[] data;
} // destructor
DSString &DSString::operator=(const DSString &rhs)
{
    len = rhs.len;
    delete[] data;
    data = new char[len + 1];
    for (size_t i = 0; i < len; i++)
    {
        data[i] = rhs.data[i];
    }
    data[len] = '\0';
    return *this;
} // assignment operator

// you can also implement the move versions for the big 5 (C+11)

size_t DSString::length() const // returns the length of the string
{
    return len;
}

char &DSString::operator[](size_t index)
{
    return data[index];
} // returns a reference to the character at the given index

/**
 * Overloaded operator+ which appends the string in the argument to this string
 */
DSString DSString::operator+(const DSString &rhs) const
{
    size_t newLen = len + rhs.len;
    char added[newLen + 1];
    for (size_t i = 0; i < len; i++)
    {
        added[i] = data[i];
    }
    for (size_t i = 0; i < rhs.len; i++)
    {
        added[i + len] = rhs.data[i];
    }
    added[newLen] = '\0';

    return added;
    // new DSString with full length
    // put in left plus right chars
}

/**
 * Standard relational operators to compare and order your strings.
 * Feel free to add additional.
 **/
bool DSString::operator==(const DSString &rhs) const
{
    if (len != rhs.len)
    {
        return false;
    }
    for (size_t i = 0; i < len; i++)
    {
        if (data[i] != rhs.data[i])
        {
            return false;
        }
    }
    return true;
}

bool DSString::operator!=(const DSString &rhs) const
{
    if (len != rhs.len)
    {
        return true;
    }
    for (size_t i = 0; i < len; i++)
    {
        if (data[i] != rhs.data[i])
        {
            return true;
        }
    }
    return false;
}

bool DSString::operator!=(const char *rhs) const
{
    size_t i = 0;
    while (rhs[i] != '\0')
    {
        i++;
    }
    if (len != i)
    {
        return true;
    }
    for (i = 0; i < len; i++)
    {
        if (data[i] != rhs[i])
        {
            return true;
        }
    }
    return false;
}

bool DSString::operator<(const DSString &rhs) const
{
    // alphabetical less than
    // a<z
    size_t index;
    if (this->len < rhs.len)
    {
        index = this->len;
    }
    else
    {
        index = rhs.len;
    }
    for (size_t i = 0; i < index; i++)
    {
        if (this->data[i] < rhs.data[i])
        {
            return true;
        }
        else if (this->data[i] > rhs.data[i])
        {
            return false;
        }
    }
    // shorter<longer
    return this->len < rhs.len;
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
    if (start > len)
    {
        return DSString();
    }
    if ((start + numChars) > len)
    {
        numChars = len - start;
    }
    char *subStr = new char[numChars + 1];
    for (size_t i = 0; i < numChars; i++)
    {
        subStr[i] = data[i + start];
    }
    subStr[numChars] = '\0';
    DSString sub(subStr);
    delete[] subStr;
    return sub;
}

/**
 * @brief Returns a new string object with all characters in lowercase
 *
 * @return DSString
 */
DSString DSString::toLower() const // look at the ASCII table for this!
{
    DSString lowerCase(*this);
    for (size_t i = 0; i < len; i++)
    {
        if (lowerCase[i] >= 65 && lowerCase[i] <= 90)
        {
            lowerCase[i] += 32;
        }
    }
    return lowerCase;
}

/**
 * the c_str function returns a pointer to a null-terminated c-string holding the
 * contents of this object. Since data already has a `\0`
 * at the end of the string in DSString so you can just return a pointer to data.
 **/
char *DSString::c_str() const
{
    return this->data;
}

// a conversion to std::string would also be nice: string string() const;
std::string DSString::string() const
{
    std::string s = "";

    for (size_t i = 0; i < len; i++)
    {
        s += data[i];
    }

    return s;
}

/**
 * Overloaded stream insertion operator to print the contents of this
 * string to the output stream in the first argument. Remember:
 * This operator needs to be implemented outside of the class as
 * a friend because it operates on the stream and not the DSString object.
 **/
std::ostream &operator<<(std::ostream &output, const DSString &rhs)
{
    for (size_t i = 0; i < rhs.length(); i++)
    {
        output << rhs.data[i];
    }
    return output;
}

// You are free to add more functionality to the class.  For example,
// you may want to add a find(...) function that will search for a
// substring within a string or a function that breaks a string into words.
// You will need a split or tokenize function.

// TODO: implement find with start index
size_t DSString::find(DSString sub, size_t startIndex = 0)
{
    if (sub == "\0")
    {
        return len;
    }
    if ((len == 0) && (sub.len == 0))
    {
        return 0;
    }
    if (*this == sub)
    {
        return 0;
    }
    if ((sub.len > len) || (sub.len > (len - startIndex)) || (sub.len == 0))
    {
        // std::cout << sub << "Not found\n";
        return len;
    }
    if (startIndex > 0)
    {
        for (size_t i = startIndex; i < len; i++)
        {
            if ((i + sub.len) > len)
            {
                break;
            }
            if (data[i] == sub.data[0])
            {
                for (size_t j = 0; j < sub.len; j++)
                {
                    if (data[i + j] != sub.data[j])
                    {
                        break;
                    }
                    else if ((j == (sub.len - 1)) && (data[i + j] == sub.data[j]))
                    {
                        return i;
                    }
                }
            }
        }
    }
    else
    {
        for (size_t i = 0; i < len; i++)
        {
            if ((i + sub.len) > len)
            {
                break;
            }
            if (data[i] == sub.data[0])
            {
                for (size_t j = 0; j < sub.len; j++)
                {
                    if (data[i + j] != sub.data[j])
                    {
                        break;
                    }
                    else if ((j == (sub.len - 1)) && (data[i + j] == sub.data[j]))
                    {
                        return i;
                    }
                }
            }
        }
    }
    // std::cout << sub << "Not found\n";
    return len;
}

// TODO: improve tokenize function to take multiple delimiters
DSString DSString::tokenize(DSString delimiter)
{
    DSString token;
    size_t index;
    // size_t low;
    if (tokenIndex > 0)
    {
        token = this->substring(tokenIndex, len - tokenIndex);
        //     for (size_t i = 0; i < delimiter.len; i++){
        //     DSString aChar(std::string(1,delimiter[i]));
        //     low = token.find(aChar);
        //     if(low < index){index=low;}
        // }
        index = token.find(delimiter);
        if (index == len)
        {
            return "\0";
        }
        token = token.substring(0, index);
        tokenIndex += index + 1;
        return token;
    }
    // for (size_t i = 0; i < delimiter.len; i++){
    //     DSString aChar(std::string(1,delimiter[i]));
    //     low = find(aChar);
    //     if(low < index){index=low;}
    // }
    index = find(delimiter);
    token = this->substring(0, index);
    tokenIndex = index + 1;
    return token;
}
