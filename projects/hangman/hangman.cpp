#include <fstream>
#include <iostream>
#include <vector>

std::vector<std::string> load_words()
{
    std::vector<std::string> words;
    std::string line;
    std::ifstream fin("word_list.txt");
    while (std::getline(fin, line))
        if (line.length() > 0)
            words.push_back(line);
    return words;
}

std::string choose_word()
{
    const std::vector<std::string> word_list = load_words();
    srand(time(nullptr));
    return word_list[rand() % word_list.size()];
}

bool display_word(const std::string& word_to_guess, const std::vector<char>& guessed_letters)
{
    bool win_status = true;
    for (const char& c: word_to_guess) {
        if (std::ranges::find(guessed_letters.begin(), guessed_letters.end(), c) != guessed_letters.end())
            std::cout << c << ' ';
        else {
            std::cout << "_ ";
            win_status = false;
        }
    }
    std::cout << '\n';
    return win_status;
}

int main()
{
    const std::string word_to_guess = choose_word();
    std::vector<char> guessed_letters;
    bool win_status = false;
    int lives = 6;
    char guess {};
    std::cout << "Welcome to Hangman!\n";
    while (lives > 0) {
        std::cout << "Lives Remaining: " << lives << '\n';
        win_status = display_word(word_to_guess, guessed_letters);
        if (win_status) {
            std::cout << "Congratulations! You guessed the word: " << word_to_guess << '\n';
            break;
        }
        std::cout << "Guess a Letter: ";
        std::cin >> guess;
        guessed_letters.push_back(guess);
        if (word_to_guess.find(guess) != std::string::npos)
            std::cout << "Correct Guess!\n";
        else {
            std::cout << "Incorrect Guess!\n";
            --lives;
        }
    }
    if (lives == 0)
        std::cout << "You lost!\n";
    std::cin.ignore();
    std::cin.get();
}