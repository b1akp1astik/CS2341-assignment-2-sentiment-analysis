#include "DSString.h"

/// @brief default constructor O(1) complexity
/// O(1) complexity, no loops
DSString::DSString()
    : data{nullptr}, len{0}
{
    data = new char[len+1];
    data[len] = '\0';
}
/// @brief parameterized constructor that converts char array O(n) complexity
/// O(n) complexity where n is length of newString with 2 n loops O(2n) = O(n)
/// @param newString const char*
DSString::DSString(const char *newString)
    : data{nullptr}, len{0}
{
    if(newString == nullptr){
        DSString();
        return;
        }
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

DSString::DSString(const char letter)
    : data{nullptr}, len{1}
{
    data = new char[len+1];
    data[0] = letter;
    data[len] = '\0';

} // constructor that converts a char

/// @brief constructor that converts std::string O(n) complexity
/// O(n) complexity where n is length of standString with 2 n loops O(2n) = O(n)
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

/// @brief copy constructor that copies a DSString O(n) complexity
/// O(n) complexity where n is length of rhs with 1 n loop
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

/// @brief destructor that deletes entire char array from heap O(n) complexity
/// O(n) complexity where n is the amount of elements in data that delete[] must call destructors for
DSString::~DSString()
{
    delete[] data;
} // destructor

/// @brief assignment operator = override that copies DSString and clears old data from heap O(n) complexity
/// O(n) complexity where n is the larger of n and d where n is length of rhs and d is destructors called in delete[] O(n+d) = O(n)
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

/// @brief length getter O(1) complexity
/// O(1) complexity, no loops
/// @return size_t len
size_t DSString::length() const // returns the length of the string
{
    return len;
}

/// @brief operator [] overide to retrieve elements of internal char array O(1) complexity
/// O(1) complexity, no loops
/// @param index size_t of index to return
/// @return char at given index
char &DSString::operator[](size_t index)
{
    return data[index];
} // returns a reference to the character at the given index

/// @brief Overloaded operator+ which appends the string in the argument to this string O(n+m) complexity
/// O(n+m) complexity where n is length of this and m is length of rhs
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

DSString& DSString::operator+=(const DSString &rhs){
    this->operator=(this->operator+(rhs));
    return *this;

}


/// @brief == operator overide compares dsstring len and char by char O(n) complexity
/// O(n) complexity where n is length of shorter string in loop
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

/// @brief != overide compares dsstring O(n) complexity
/// O(n) complexity where n is length of shorter string in loop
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

/// @brief operator != overide compares dsstring with char array O(n) complexity
/// O(n) complexity where n is length of shorter string in loop with 2 n loops O(2n)=O(n)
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

/// @brief operator < overide compares dsstring O(n) complexity
/// O(n) complexity where n is length of shorter string in loop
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
 * @brief creates substring of dsstring O(n) complexity
 * the substring method returns a new string object that contains a
 * sequence of characters from this string object.
 * O(n) complexity where n is length of numchars, there is also delete but O(n+d) = O(n)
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
 * @brief Returns a new string object with all characters in lowercase O(n) complexity
 *  uses ASCII values
 * O(n) complexity where n is len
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

DSString DSString::stripRepeatChars() const
{
    DSString stripped(data[0]);
    for (size_t i = 1; i < len; i++)
    {
        if(data[i] != data[i-1]){
            stripped+=data[i];
        }
    }
    return stripped;
}

/**
 * @brief converts to c-string O(1) complexity
 * the c_str function returns a pointer to a null-terminated c-string holding the
 * contents of this object. Since data already has a `\0`
 * at the end of the string in DSString so you can just return a pointer to data.
 * /// O(1) complexity, no loops
 * @return char* pointer to this data
 **/
char *DSString::c_str() const
{
    return this->data;
}

/// @brief converts DSString to std::string O(n) complexity
/// O(n) complexity where n is len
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
 * @brief Overloaded stream insertion operator to print the contents of this, O(n) complexity
 * string to the output stream in the first argument. Remember:
 * This operator needs to be implemented outside of the class as
 * a friend because it operates on the stream and not the DSString object.
 * allows use of << operator for print functionality to ostream
 * O(n) complexity where n is length of rhs
 **/
std::ostream &operator<<(std::ostream &output, const DSString &rhs)
{
    for (size_t i = 0; i < rhs.length(); i++)
    {
        output << rhs.data[i];
    }
    return output;
}

/// @brief find function for substrings within this DSString, returns len if nothing found O(n*m) complexity
/// O(n*m) complexity where n is length of len and m is length of substring in the nested loop worst case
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

/// @brief parses this dsstring up to passed delimiter. on subsequent calls resumes tokenizing at index of last delimiter plus 1, O(n*m) complexity
/// O(n*m+s) complexity where n*m is complexity of find function and s is complexity of substring function,
/// which worst case happens twice O(n*m+2s) = O(n*m)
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
