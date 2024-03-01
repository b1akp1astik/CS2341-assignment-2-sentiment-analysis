#include "Word.h"

// constructors and functions implemented

Word::Word()
    : theWord{""}, count{0}, sentiment{2}
{
}

Word::Word(DSString newWord)
    : count{1}, sentiment{2}
{
    theWord = newWord;
}

Word &Word::operator++()
{
    ++count;
    return *this;
}

Word Word::operator++(int)
{
    Word temp = *this;
    count++;
    return temp;
}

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

void Word::setSentiment(int s)
{
    sentiment = s;
}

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

void Word::plusGood()
{
    goodTweets++;
}

void Word::plusBad()
{
    badTweets++;
}

size_t Word::getCount() const
{
    return count;
}

DSString Word::getWord() const
{
    return theWord;
}

int Word::getSentiment() const
{
    return sentiment;
}

size_t Word::getGood() const
{
    return goodTweets;
}

size_t Word::getBad() const
{
    return badTweets;
}

void Word::print() const
{
    std::cout << theWord << " appeared " << count << " times. Sentiment is: " << sentiment << "\n";
}