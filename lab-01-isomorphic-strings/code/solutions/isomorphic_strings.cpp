#include <cassert>
#include <iostream>
#include <string>
#include <unordered_map>

bool isIsomorphic(const std::string &first, const std::string &second) {
    if (first.size() != second.size()) {
        return false;
    }

    std::unordered_map<char, char> firstToSecond;
    std::unordered_map<char, char> secondToFirst;
    for (std::size_t i = 0; i < first.size(); ++i) {
        const char firstCharacter = first[i];
        const char secondCharacter = second[i];

        const auto firstMapping = firstToSecond.find(firstCharacter);
        const auto secondMapping = secondToFirst.find(secondCharacter);
        if (firstMapping != firstToSecond.end() || secondMapping != secondToFirst.end()) {
            if (firstMapping == firstToSecond.end() || secondMapping == secondToFirst.end() ||
                firstMapping->second != secondCharacter || secondMapping->second != firstCharacter) {
                return false;
            }
        } else {
            firstToSecond.emplace(firstCharacter, secondCharacter);
            secondToFirst.emplace(secondCharacter, firstCharacter);
        }
    }
    return true;
}

void runTests() {
    assert(isIsomorphic("egg", "add") == true);
    assert(isIsomorphic("foo", "bar") == false);
    assert(isIsomorphic("paper", "title") == true);
    assert(isIsomorphic("123", "321") == true);
    assert(isIsomorphic("1234567890", "0987654321") == true);
    assert(isIsomorphic("123123", "321321") == true);
    assert(isIsomorphic("abc", "xyz") == true);
    assert(isIsomorphic("ab", "aa") == false);
    assert(isIsomorphic("abab", "cdcd") == true);
    assert(isIsomorphic("abab", "cddc") == false);
    assert(isIsomorphic("paperpaperpaper", "paperpaperpaper") == true);
    assert(isIsomorphic("appleapple", "alivealive") == false);
    assert(isIsomorphic("AbnerAbner", "AbneyAbney") == true);
    assert(isIsomorphic("egg1234567890", "add0987654321") == true);
    assert(isIsomorphic("foo1234567890", "bar0987654321") == false);
    assert(isIsomorphic("abcdeabcdeabcdeabcdeabcdeabcdeabcdeabcdeabcdea",
                        "bcdefbcdefbcdefbcdefbcdefbcdefbcdefbcdefbcdefb") == true);
    assert(isIsomorphic("12345678901234567890123456789012345678901234567890",
                        "09876543210987654321098765432109876543210987654321") == true);
    std::cout << "Все тесты пройдены.\n";
}

int main() {
    runTests();

    std::string first;
    std::string second;
    while (std::cin >> first >> second) {
        if (isIsomorphic(first, second)) {
            std::cout << "true\n";
        } else {
            std::cout << "false\n";
        }
    }
}
