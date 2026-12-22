#pragma once
#include <string>
#include <vector>

struct Flashcard {
    int id;
    std::string question;
    std::string answer;
};

std::string urlEncode(const std::string& s);
std::string urlDecode(const std::string& s);

// Keeps flashcards in memory and saves every change to a file.
class FlashcardStore {
public:
    explicit FlashcardStore(const std::string& path);
    const std::vector<Flashcard>& all() const { return cards_; }
    bool add(const std::string& question, const std::string& answer);
    bool update(int id, const std::string& question, const std::string& answer);
    bool remove(int id);
private:
    bool save() const;
    std::string path_;
    std::vector<Flashcard> cards_;
    int nextId_ = 1;
};
