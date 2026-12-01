#include <iostream>
#include <string>

bool isPalindrome(const std::string &text, std::size_t left, std::size_t right) {
    while (left < right) {
        if (text[left] != text[right]) {
            return false;
        }
        ++left;
        --right;
    }
    return true;
}

int findPalindromeSuffixStart(const std::string &text) {
    for (std::size_t start = 0; start < text.size(); ++start) {
        if (isPalindrome(text, start, text.size() - 1)) {
            return static_cast<int>(start);
        }
    }
    return -1;
}

int main() {
    std::string text;
    if (!(std::cin >> text)) {
        return 1;
    }
    std::cout << findPalindromeSuffixStart(text);
}