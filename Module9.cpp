#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>

enum class TreeType {
    OAK,
    MAPLE,
    PINE,
    BIRCH,
    UNKNOWN
};

std::string treeTypeToString(TreeType type) {
    switch (type) {
    case TreeType::OAK: return "Oak";
    case TreeType::MAPLE: return "Maple";
    case TreeType::PINE: return "Pine";
    case TreeType::BIRCH: return "Birch";
    case TreeType::UNKNOWN: return "Unknown";
    default: return "N/A";
    }
}

class Tree {
private:
    static int total_trees_created_;

    int id_;
    std::string name_;
    TreeType type_;

public:
    Tree(const std::string& name, TreeType type)
        : name_(name), type_(type) {

        this->id_ = ++total_trees_created_;
        std::cout << "[Tree #" << this->id_ << "] " << name_ << " created. Type: " << treeTypeToString(type_) << std::endl;
    }

    Tree(const Tree& other)
        : id_(other.id_), name_(other.name_), type_(other.type_) {
        std::cout << "[Tree #" << this->id_ << "] " << name_ << " copied." << std::endl;
    }

   

    void wind() const {
        std::cout << "--- Wind --- Tree: " << name_ << " (ID: " << id_ << ") sways gently." << std::endl;
    }

    int getID() const {
        return id_;
    }

    const std::string& getName() const {
        return name_;
    }

    TreeType getType() const {
        return type_;
    }
};

int Tree::total_trees_created_ = 0;

class Forest {
private:
    std::string name_;
    std::vector<Tree> trees_;

public:
    Forest(const std::string& name) : name_(name) {
        std::cout << "[Forest] Forest " << name_ << " established." << std::endl;
    }

    size_t getTreesNumber() const {
        return trees_.size();
    }

    void growUp(const Tree& tree) {
        trees_.push_back(tree);
        std::cout << "[Forest " << name_ << "] Tree '" << tree.getName() << "' (ID: " << tree.getID() << ") was planted." << std::endl;
    }

    void cutAll() {
        std::cout << "\n[Forest " << name_ << "] Initiating cutAll()... " << std::endl;
        if (trees_.empty()) {
            std::cout << "  (Forest is already empty.)" << std::endl;
            return;
        }
        trees_.clear();
        std::cout << "  (All trees in the forest have been removed.)" << std::endl;
    }

    Forest operator+(const Forest& other) const {
        std::string new_name = this->name_ + "+" + other.name_;
        Forest new_forest(new_name);

        new_forest.trees_.reserve(this->trees_.size() + other.trees_.size());
        new_forest.trees_.insert(new_forest.trees_.end(), this->trees_.begin(), this->trees_.end());
        new_forest.trees_.insert(new_forest.trees_.end(), other.trees_.begin(), other.trees_.end());

        std::cout << "[Operator+] Forests merged. New forest: " << new_name << ". Total trees: " << new_forest.getTreesNumber() << std::endl;
        return new_forest;
    }

    void listTrees() const {
        std::cout << "\n--- Forest " << name_ << " Status ---" << std::endl;
        std::cout << "Total Trees: " << getTreesNumber() << std::endl;
        if (trees_.empty()) {
            std::cout << " (Empty.)" << std::endl;
            return;
        }
        for (const auto& tree : trees_) {
            std::cout << "  - ID: " << tree.getID()
                << ", Name: " << tree.getName()
                << ", Type: " << treeTypeToString(tree.getType()) << std::endl;
        }
    }
};

int main() {
    std::cout << "Start" << std::endl;
    
    Tree tree1("Ancient Oak", TreeType::OAK);
    Tree tree2("Silver Birch", TreeType::BIRCH);
    Tree tree3("Red Maple", TreeType::MAPLE);

    std::cout << "\n[MAIN] Total trees created so far: " << tree3.getID() << std::endl;

    Forest northern_forest("Northern_Hills");
    Forest southern_forest("Southern_Plains");

    northern_forest.growUp(tree1);
    northern_forest.growUp(tree2);

    southern_forest.growUp(tree3);

    northern_forest.listTrees();
    southern_forest.listTrees();

    tree1.wind();

    std::cout << "\n[MAIN] Merging Northern_Hills + Southern_Plains..." << std::endl;
    Forest mega_forest = northern_forest + southern_forest;

    mega_forest.listTrees();

    southern_forest.cutAll();
    southern_forest.listTrees();

    std::cout << "\n[MAIN] Program ends. Objects go out of scope." << std::endl;

    return 0;
}