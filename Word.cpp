#include "Word.h"

// constructors and functions implemented

// default constructor
Word::Word()
    : theWord{""}, count{0}, sentiment{2}
{
}
// dsstring constructor
Word::Word(DSString newWord)
    : count{1}, sentiment{2}
{
    theWord = newWord;
}
// increment ++ prefix overide to add to count
Word &Word::operator++()
{
    ++count;
    return *this;
}
// increment ++ postfix overide to add to count
Word Word::operator++(int)
{
    Word temp = *this;
    count++;
    return temp;
}
// == overide for words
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
// == overide for dsstrings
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
// != overide for words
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
// != overide for dsstrings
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
// < overide for words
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
// < overide for dsstrings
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
// sets sentiment with passed int
void Word::setSentimentAs(int s)
{
    sentiment = s;
}
// function that determines sentiment by comparing wether it was present in more good or bad tweets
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
// increment good count
void Word::plusGood()
{
    goodTweets++;
}
// increment bad count
void Word::plusBad()
{
    badTweets++;
}
// returns the count variable
size_t Word::getCount() const
{
    return count;
}
// returns DSString word
DSString Word::getWord() const
{
    return theWord;
}
// returns sentiment of word
int Word::getSentiment() const
{
    return sentiment;
}
// returns good count
size_t Word::getGood() const
{
    return goodTweets;
}
// returns bad count
size_t Word::getBad() const
{
    return badTweets;
}
// print function used for testing
void Word::print() const
{
    std::cout << theWord << " appeared " << count << " times. Sentiment is: " << sentiment << "\n";
}