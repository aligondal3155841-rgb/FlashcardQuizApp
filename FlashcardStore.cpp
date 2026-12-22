#include "FlashcardStore.h"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>

std::string urlEncode(const std::string& s) {
    std::string out;
    for (unsigned char c : s) {
        if (std::isalnum(c)) out += static_cast<char>(c);
        else {
            char buf[4];
            std::snprintf(buf, sizeof buf, "%%%02X", c);
            out += buf;
        }
    }
    return out;
}

std::string urlDecode(const std::string& s) {
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '+') out += ' ';
        else if (s[i] == '%' && i + 2 < s.size()) {
            out += static_cast<char>(std::strtol(s.substr(i + 1, 2).c_str(), nullptr, 16));
            i += 2;
        } else out += s[i];
    }
    return out;
}

FlashcardStore::FlashcardStore(const std::string& path) : path_(path) {
    std::ifstream in(path_);
    if (!in) {  // first run: add sample cards
        add("What does OOP stand for?", "Object-Oriented Programming");
        add("Which keyword creates an object on the heap in C++?", "new");
        add("What does HTML stand for?", "HyperText Markup Language");
        return;
    }
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream row(line);
        int id;
        std::string q, a;
        if (row >> id >> q >> a) {
            cards_.push_back({id, urlDecode(q), urlDecode(a)});
            if (id >= nextId_) nextId_ = id + 1;
        }
    }
}

bool FlashcardStore::save() const {
    std::ofstream out(path_, std::ios::trunc);
    for (const auto& c : cards_)
        out << c.id << ' ' << urlEncode(c.question) << ' ' << urlEncode(c.answer) << '\n';
    out.flush();
    return static_cast<bool>(out);
}

bool FlashcardStore::add(const std::string& q, const std::string& a) {
    cards_.push_back({nextId_++, q, a});
    return save();
}

bool FlashcardStore::update(int id, const std::string& q, const std::string& a) {
    for (auto& c : cards_)
        if (c.id == id) {
            c.question = q;
            c.answer = a;
            return save();
        }
    return false;
}

bool FlashcardStore::remove(int id) {
    for (auto it = cards_.begin(); it != cards_.end(); ++it)
        if (it->id == id) {
            cards_.erase(it);
            return save();
        }
    return false;
}
