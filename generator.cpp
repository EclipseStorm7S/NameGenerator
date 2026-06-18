#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>

class ModelLayer {
public:
    char character;
    int count;
    std::vector<ModelLayer> layer;

    ModelLayer(char c = 'a') : character(c), count(0) {}

    void addLayer(const std::string& text) {
        if (text.length() >= 1) {
            char current = std::tolower(text[0]);
            bool found = false;

            for (auto& entry : layer) {
                if (entry.character == current) {
                    entry.count += 1;
                    entry.addLayer(text.substr(1));
                    found = true;
                    break;
                }
            }

            if (!found) {
                ModelLayer entry(current);
                entry.count += 1;
                entry.addLayer(text.substr(1));
                layer.push_back(entry);
            }
        }
    }

    // Weighted random selection based on count
    ModelLayer* getRandomChild() {
        if (layer.empty()) return nullptr;

        int total = 0;
        for (const auto& entry : layer) {
            total += entry.count;
        }

        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(1, total);

        int r = dist(gen);

        for (auto& entry : layer) {
            r -= entry.count;
            if (r <= 0) {
                return &entry;
            }
        }

        return nullptr; // fallback (shouldn't happen)
    }

    ModelLayer* getEndChild(const std::string text) {
        for (auto& child : layer) {
            if (child.character == std::tolower(text[0])){
                if (text.length() > 1){
                    return child.getEndChild(text.substr(1));
                } else {
                    return &child;
                }
            }
        }
        //Nothing found, should be quite common actually
        return nullptr;
    }
};

std::vector<std::string> splitCSV(const std::string& line) {
    std::vector<std::string> result;
    std::stringstream ss(line);
    std::string item;

    while (std::getline(ss, item, ',')) {
        // trim whitespace
        item.erase(item.begin(), std::find_if(item.begin(), item.end(), [](unsigned char ch) { return !std::isspace(ch); }));
        item.erase(std::find_if(item.rbegin(), item.rend(), [](unsigned char ch) { return !std::isspace(ch); }).base(), item.end());

        if (!item.empty()) {
            result.push_back(item);
        }
    }
    return result;
}

int main() {
    std::cout << "Path to CSV containing names: ";
    std::string filename;
    std::cin >> filename;

    int complexity;
    std::cout << "Pattern adherence (2+, default is 5): ";
    std::cin >> complexity;
    if (!(complexity >= 2)) {
        complexity = 2;
    }

    std::cout << "Building model, please wait...\n";
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open name file.\n";
        return 1;
    }

    ModelLayer root('*'); // root node
    std::string line;

    while (std::getline(file, line)) {
        std::vector<std::string> names = splitCSV(line);

        for (const auto& name : names) {
            for (size_t i = 0; i < name.length(); ++i) {
                size_t len = std::min<size_t>(complexity-1, name.length() - i);
                std::string chunk = name.substr(i, len);
                root.addLayer(chunk);
            }
        }
    }

    file.close();

    std::cout << "Model built successfully.\n";

while (true) {
        int userInput;
        std::cout << "Enter name length: ";
        if (!(std::cin >> userInput)) {
            break; // non-integer input (e.g., "hello")
        }
        if (userInput <= 0) {
            break; // invalid length
        }
        //starting the generation
        std::string outputString = "";
        ModelLayer* start = root.getRandomChild();
        if (start != nullptr) { //Shouldn't ever fail but whatever
            outputString += start->character; //Seed value
        }

        for (int i = 1; i < userInput; ++i) {
            ModelLayer* next = nullptr;
            ModelLayer* chosen = nullptr;

            //This next bit is kinda complex, but essentially checks for matching strings.
            for (int len = std::min(complexity, (int)outputString.length()); len >= 1; --len) {
                std::string suffix = outputString.substr(outputString.length() - len, len);
                next = root.getEndChild(suffix);
                if (next != nullptr){
                    chosen = next->getRandomChild();
                    if (chosen != nullptr) break;
                }
            }

            if (chosen == nullptr) break;

            outputString += chosen->character;
        }

        std::cout << "Generated: " << outputString << "\n";
    }

    std::cout << "Thanks for using my program!\n";
    return 0;
}
