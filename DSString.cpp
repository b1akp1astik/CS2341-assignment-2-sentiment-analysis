#include "DSString.h"

// default constructor
DSString::DSString()
    : data{nullptr}, len{0}
{
}
/// @brief parameterized constructor that converts char array
/// @param newString const char*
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

/// @brief constructor that converts std::string
/// @param standString std::string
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

/// @brief copy constructor that copies a DSString
/// @param rhs DSString to be copied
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

/// @brief destructor that deletes entire char array from heap
DSString::~DSString()
{
    delete[] data;
} // destructor

/// @brief assignment operator = override that copies DSString and clears old data from heap
/// @param rhs DSString to copy
/// @return returns new dsstring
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

/// @brief length getter
/// @return size_t len
size_t DSString::length() const // returns the length of the string
{
    return len;
}

/// @brief operator [] overide to retrieve elements of internal char array
/// @param index size_t of index to return
/// @return char at given index
char &DSString::operator[](size_t index)
{
    return data[index];
} // returns a reference to the character at the given index

/// @brief Overloaded operator+ which appends the string in the argument to this string
/// @param rhs DSString to append
/// @return new DSString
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

/// @brief == operator overide compares dsstring len and char by char
/// @param rhs dsstring to compare
/// @return bool true or false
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

/// @brief != overide compares dsstring
/// @param rhs dsstring to compare
/// @return returns bool true or false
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

/// @brief operator != overide compares dsstring with char array
/// @param rhs const char* to compare
/// @return bool true or false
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

/// @brief operator < overide compares dsstring
/// @param rhs dsstring to compare
/// @return bool true or false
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
 * @param start index
 * @param numchars total characters to put into substring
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
 *  uses ASCII values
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
 * converts to c-string,
 * the c_str function returns a pointer to a null-terminated c-string holding the
 * contents of this object. Since data already has a `\0`
 * at the end of the string in DSString so you can just return a pointer to data.
 * @return char* pointer to this data
 **/
char *DSString::c_str() const
{
    return this->data;
}

/// @brief converts DSString to std::string
/// @return std::string copy of this DSString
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
 * allows use of << operator for print functionality to ostream
 **/
std::ostream &operator<<(std::ostream &output, const DSString &rhs)
{
    for (size_t i = 0; i < rhs.length(); i++)
    {
        output << rhs.data[i];
    }
    return output;
}

/// @brief find function for substrings within this DSString, returns len if nothing found
/// @param sub substring to search for
/// @param startIndex index to begin search for, default set to zero but any index may be passed
/// @return size_t start index substring found at
size_t DSString::find(DSString sub, size_t startIndex = 0)
{
    // error checks to ensure stays in bounds of char array
    // and avoid looping through array if strings identical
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
        return len;
    }
    // checks if given start index and begins search there
    if (startIndex > 0)
    { // compares each char of data until match is found then starts nested loop to see if the full string matches
        for (size_t i = startIndex; i < len; i++)
        {
            // break loop if out of bounds imminent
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
    { // compares each char of data until match is found then starts nested loop to see if the full string matches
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
    return len;
}

/// @brief parses this dsstring up to passed delimiter. on subsequent calls resumes tokenizing at index of last delimiter plus 1
/// @param delimiter delimiter to cut off new substring at
/// @return new DSString substring
DSString DSString::tokenize(DSString delimiter)
{
    DSString token;
    size_t index;
    // checks for last known index
    if (tokenIndex > 0)
    { // creates substring from last index and begins tokenizing there
        token = this->substring(tokenIndex, len - tokenIndex);
        index = token.find(delimiter);
        if (index == len)
        {
            return "\0";
        }
        token = token.substring(0, index);
        // sets index in memory at 1 index past delimiter
        tokenIndex += index + 1;
        return token;
    }
    index = find(delimiter);
    token = this->substring(0, index);
    // sets index in memory at 1 index past delimiter
    tokenIndex = index + 1;
    return token;
}
