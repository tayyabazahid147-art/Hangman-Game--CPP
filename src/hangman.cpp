#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>

using namespace std;

const string WORDS[] = {"island", "mountain", "rocks", "trees", "hut", "river"};
const int elements = sizeof(WORDS) / sizeof(WORDS[0]);

string chooseWord()
{
    return WORDS[rand() % elements];
}

int contains(const string& word, char guess)
{
    for (int i = 0; i < word.length(); ++i)
    {
        if (word[i] == guess)
        {
            return i;
        }
    }
    return -1;
}

string enteredWord(const string& word, const string& guessedLetters)
{
    string entered;

    for (int i = 0; i < word.length(); ++i)
    {
        int foundIndex = contains(guessedLetters, word[i]);

        if (foundIndex != -1)
        {
            entered += guessedLetters[foundIndex];
        }
        else
        {
            entered += "_";
        }
    }

    return entered;
}

void drawHangman(int attemptsLeft)
{
    cout << " ____" << endl;
    cout << " |" << endl;

    if (attemptsLeft <= 6)
        cout << " |     O" << endl;
    else
        cout << " |" << endl;

    if (attemptsLeft <= 5)
        cout << " |    /|\\" << endl;
    else
        cout << " |" << endl;

    if (attemptsLeft <= 4)
        cout << " |    / \\" << endl;
    else
        cout << " |" << endl;

    cout << "_|_" << endl;
}

int main()
{
    srand(time(0));

    string word = chooseWord();
    string guessedLetters;

    const int MAX_ATTEMPTS = 7;
    int attemptsLeft = MAX_ATTEMPTS;

    cout << "Welcome to Hangman!" << endl;
    cout << "Try to guess the word!" << endl;

    while (attemptsLeft > 0)
    {
        cout << "\nAttempts left: " << attemptsLeft << endl;

        drawHangman(attemptsLeft);

        string displayWord = enteredWord(word, guessedLetters);

        cout << "Word: " << displayWord << endl;

        if (displayWord == word)
        {
            cout << "Congratulations! You guessed the word!" << endl;
            break;
        }

        cout << "Enter a letter: ";

        char guess;
        cin >> guess;

        if (contains(word, guess) != -1)
        {
            cout << "Correct guess!" << endl;
            guessedLetters += guess;
        }
        else
        {
            cout << "Incorrect guess!" << endl;
            attemptsLeft--;
        }
    }

    if (attemptsLeft == 0)
    {
        cout << "Sorry, you ran out of attempts! The word was: " << word << endl;
        drawHangman(attemptsLeft);
    }

    return 0;
}
