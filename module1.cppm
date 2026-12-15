module;

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <stdexcept>
#include <chrono>
#include <fstream>

export module LibItems;

using namespace std;

export enum class ActionType { borrowItem, returnItem };

export class Transaction {
private: 
    string itemId;
    string userId;
    string date;
    ActionType actionType;
public:
    // Constructor: 
    Transaction(string itemid, string userid, string date, ActionType type)
     : itemId(itemid), userId(userid), date(date), actionType(type) {}
     
    // Getters: 
    string getItemId() { return itemId; }
    string getUserId() { return userId; }
    string getDate() { return date; }
    ActionType getType() { return actionType; }
};

export class Item {
protected:
    // TODO: Add protected members
    string title;
    string id;
    bool isAvailable;
    int year;
    
public:
    // TODO: Constructor
    Item(const string& itemTitle, const string& itemId, int publicationYear)
        : title(itemTitle), id(itemId), year(publicationYear) {
        isAvailable = true;
    }
    
    // TODO: Virtual destructor
    virtual ~Item() = default;
    
    // TODO: Pure virtual functions
    virtual string getType() const = 0;
    virtual double calculateLateFee(int daysLate) const = 0;
    virtual string getDisplayInfo() const = 0;
    
    // TODO: Regular virtual functions
    virtual void checkout() { isAvailable = false; }
    virtual void returnItem() { isAvailable = true; }
    
    // TODO: Non-virtual functions
    string getId() const { return id; }
    string getTitle() const { return title; }
    bool getIsAvailable() const { return isAvailable; }
    int getYear() const { return year; }
};

// class Book
export class Book : public Item {
private:
    string author;
    string isbn;
    int pages;
    
public:
    Book(const string& title, const string& id, int year, 
    const string& bookAuthor, const string& bookIsbn, int pageCount) 
        : Item(title, id, year), author(bookAuthor), isbn(bookIsbn), pages(pageCount) {}
    
    string getType() const override { return "Book"; }
    double calculateLateFee(int daysLate) const override { 
        return (static_cast<double>(daysLate) * 50.0); 
    }
    string getDisplayInfo() const override { 
        return ("Book: " + title 
            + "\nAuthor: " + author);
    }
    
    string getAuthor() const { return author; }
    string getIsbn() const { return isbn; }
    int getPages() const { return pages; }
};

export class Magazine : public Item {
private:
    int issueNumber;
    string month;
    
public:
    Magazine(const string& title, const string& id, int year, 
        string& month, int number)
        : Item(title, id, year), month(month), issueNumber(number) {}
        
    string getType() const override { return "Magazine"; }
    
    double calculateLateFee(int daysLate) const override { 
        return (static_cast<double>(daysLate) * 30.0);
    }
    string getDisplayInfo() const override { 
        return ("Magazine: " + month);
    }
};

export class DVD : public Item {
private:
    string director;
    int duration; // in minutes
    string rating;
    
public:
    DVD(const string& title, const string& id, int year, 
        string& director, int dur, string& rating)
        : Item(title, id, year), director(director), duration(dur), rating(rating) {}
        
    string getType() const override { return "DVD"; }
    
    double calculateLateFee(int daysLate) const override { 
        return (static_cast<double>(daysLate) * 100.0);
    }
    string getDisplayInfo() const override { 
        return ("DVD: " + title + "\ndirector: " + director + "\nrating: " + rating);
    }
};

export class Library {
private:
    vector<unique_ptr<Item>> items;
    string libraryName;
    int maxItems;
    int checkedOutItems;
    int availableItems;
    
public:
    Library(const string& name, int capacity = 1000)
        : libraryName(name), maxItems(capacity), checkedOutItems(0), availableItems(0)
    {
        items.reserve(capacity);
    }
    
    void addItem(unique_ptr<Item>& item) { 
        // make sure item is not pointing to nullptr
        if (item) {
            // add item to vector
            item->returnItem();
            items.push_back(move(item)); 
            availableItems++;
        }
    }
    
    Item* findItemById(const string& id) { 
        for (const auto& item : items) {
            if (item->getId() == id) {
                return item.get();
            }
        }
        cout << "No item with id '" + id + "' found in Library!" << endl;
        return nullptr;
    }
    
    vector<Item*> findItemsByTitle(const string& title) { 
        vector<Item*> matches;
        matches.reserve(3);
        for (const auto& item : items) {
            if ( (item->getTitle()).find(title) != string::npos ) {
                matches.push_back(item.get());
            }
        }
        if (matches.size() == 0) {
            cout << "No item with title '" + title + "' found in Library!" << endl;
        }
        return matches;
    }
    
    bool checkoutItem(const string& id) { 
        Item* item = findItemById(id);
        if (item == nullptr) {
            return false;
        }
        item->checkout();
        checkedOutItems++;
        availableItems--;
        return true;
    }
    
    bool returnItem(const string& id) { 
        Item* item = findItemById(id);
        if (item == nullptr) {
            return false;
        }
        item->returnItem();
        availableItems++;
        checkedOutItems--;
        return true;
    }
    
    vector<Item*> getAvailableItems() const { 
        vector<Item*> availableItems;
        availableItems.reserve(6);
        for (const auto& item : items) {
            if (item->getIsAvailable()) {
                availableItems.push_back(item.get());
            }
        }
        if (availableItems.size() == 0) {
            cout << "No available items" << endl;
        }
        return availableItems;
    }
    
    vector<Item*> getCheckedOutItems() const { 
        vector<Item*> checkedItems;
        checkedItems.reserve(6);
        for (const auto& item : items) {
            if (!(item->getIsAvailable())) {
                checkedItems.push_back(item.get());
            }
        }
        if (checkedItems.size() == 0) {
            cout << "No checkedOut items" << endl;
        }
        return checkedItems;
    }
    
    size_t getTotalItems() const { return items.size(); }
    
    size_t getAvailableCount() const { return availableItems; }
    
    size_t getCheckedOutCount() const { return checkedOutItems; }
    
    double calculateTotalLateFees(int daysLate) const { 
        double lateFees = 0;
        for (const auto& item : items) {
            if (!(item->getIsAvailable())) {
                lateFees += item->calculateLateFee(daysLate);
            }
        }
        return lateFees;
    }
};

