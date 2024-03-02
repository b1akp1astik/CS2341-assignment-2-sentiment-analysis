#include "Word.h"

// constructors and functions implemented

/// @brief default constructor O(1) complexity
Word::Word()
    : theWord{""}, count{0}, sentiment{2}
{
}
/// @brief dsstring constructor, O(1) complexity
Word::Word(DSString newWord)
    : count{1}, sentiment{2}
{
    theWord = newWord;
}
/// @brief increment ++ prefix overide to add to count, O(1) complexity
Word &Word::operator++()
{
    ++count;
    return *this;
}
/// @brief increment ++ postfix overide to add to count, O(1) complexity
Word Word::operator++(int)
{
    Word temp = *this;
    count++;
    return temp;
}
/// @brief == overide for words, O(n) complexity
/// where n is length of shortest word being compared
bool Word::operator==(const Word &rhs) const
{
    if (theWord == rhs.theWord)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/// @brief == overide for dsstrings, O(n) complexity
/// where n is length of shortest word being compared
bool Word::operator==(const DSString &rhs) const
{
    if (theWord == rhs)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/// @brief != overide for words, O(n) complexity
/// where n is length of shortest word being compared
bool Word::operator!=(const Word &rhs) const
{
    if (theWord != rhs.theWord)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/// @brief != overide for dsstrings, O(n) complexity
/// where n is length of shortest word being compared
bool Word::operator!=(const DSString &rhs) const
{
    if (theWord != rhs)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/// @brief < overide for words, O(n) complexity
/// where n is length of shortest word being compared
bool Word::operator<(const Word &rhs) const
{
    if (theWord < rhs.theWord)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/// @brief < overide for dsstrings, O(n) complexity
/// where n is length of shortest word being compared
bool Word::operator<(const DSString &rhs) const
{
    if (theWord < rhs)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/// @brief sets sentiment with passed int, O(1) complexity
void Word::setSentimentAs(int s)
{
    sentiment = s;
}
/// @brief function that determines sentiment by comparing wether it was present in more good or bad tweets, O(1) complexity
void Word::setSentiment()
{
    if (goodTweets > badTweets)
    {
        sentiment = 4;
    }
    else
    {
        sentiment = 0;
    }
}
/// @brief increment good count, O(1) complexity
void Word::plusGood()
{
    goodTweets++;
}
/// @brief increment bad count, O(1) complexity
void Word::plusBad()
{
    badTweets++;
}
/// @brief returns the count variable, O(1) complexity
size_t Word::getCount() const
{
    return count;
}
/// @brief returns DSString word, O(1) complexity
DSString Word::getWord() const
{
    return theWord;
}
/// @brief returns sentiment of word, O(1) complexity
int Word::getSentiment() const
{
    return sentiment;
}
/// @brief returns good count, O(1) complexity
size_t Word::getGood() const
{
    return goodTweets;
}
/// @brief returns bad count, O(1) complexity
size_t Word::getBad() const
{
    return badTweets;
}
/// @brief print function used for testing, O(n) complexity
/// where n is length of word being printed
void Word::print() const
{
    std::cout << theWord << " appeared " << count << " times. Sentiment is: " << sentiment << "\n";
}