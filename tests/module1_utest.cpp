#include <iostream>
#include <vector>
#include <gtest/gtest.h>

import LibItems;

TEST(LibManagerTests, TransactionTests) {
    // Create object: 
    std::string itemId = "A01";
    std::string userId = "JS02";
    std::string date = "2025-11-09";
    ActionType actionType = ActionType::borrowItem;
    Transaction newTransaction(itemId, userId, date, actionType);
    
    // Test object: 
    EXPECT_EQ(newTransaction.getItemId(), itemId);
    EXPECT_EQ(newTransaction.getUserId(), userId);
    EXPECT_EQ(newTransaction.getDate(), date);
    EXPECT_EQ(newTransaction.getType(), ActionType::borrowItem);
}

TEST(LibManagerTests, BookTests) {

    // Create object: Book
    std::string title = "My Book Title";
    std::string id = "A01";
    int year = 1958;
    std::string author = "Aristotle";
    std::string isbn = "123456";
    int pages = 256;
    Book book(title, id, year, author, isbn, pages); 
    
    // Test 1: getType
    EXPECT_TRUE(book.getType() == "Book");
    
    // Test 2: 
    std::string infoStr = "Book: " + title + "\nAuthor: " + author;
    EXPECT_TRUE(book.getDisplayInfo() == infoStr);
    std::cout << "DisplayInfo() output:\n" << infoStr << std::endl;
    
    // Test 3: Item pure virtual function implementations
    EXPECT_TRUE(book.getAuthor() == author);
    EXPECT_TRUE(book.getIsbn() == isbn);
    EXPECT_TRUE(book.getPages() == pages);
    double delta = 0.0001;
    double result = book.calculateLateFee(2);
    EXPECT_TRUE((result > 100.0 - delta) && (result < 100.0 + delta));
    
    // Test 4: base class methods: 
    EXPECT_EQ(book.getId(), id); 
    EXPECT_EQ(book.getTitle(), title);
    EXPECT_TRUE(book.getIsAvailable());
    EXPECT_EQ(book.getYear(), year);
    
    // Test 5: base virtual methods: 
    book.checkout();
    EXPECT_FALSE(book.getIsAvailable());
    book.returnItem();
    EXPECT_TRUE(book.getIsAvailable());
}

TEST(LibManagerTests, MagTests) {

    // Create object: Book
    std::string title = "Spiderman the 3rd one";
    std::string id = "X01";
    int year = 1990;
    int issueNr = 1;
    std::string month = "November";
    Magazine mag(title, id, year, month, issueNr); 
    
    // Test 1: getType
    EXPECT_TRUE(mag.getType() == "Magazine");
    
    // Test 2: displayInfo
    std::string infoStr = "Magazine: " + month;
    EXPECT_TRUE(mag.getDisplayInfo() == infoStr);
    std::cout << "DisplayInfo() output:\n" << infoStr << std::endl;
    
    // Test 3: calculateLateFee
    double delta = 0.0001;
    double result = mag.calculateLateFee(2);
    EXPECT_TRUE((result > 60.0 - delta) && (result < 60.0 + delta));
}

TEST(LibManagerTests, dvdTests) {

    // Create object: Book
    std::string title = "Noo, not the goat!";
    std::string director = "the Spielberg";
    std::string id = "W01";
    int year = 1993;
    int duration = 126;
    std::string rating = "MASTERPIECE!";
    DVD dvd(title, id, year, director, duration, rating); 
    
    // Test 1: getType
    EXPECT_TRUE(dvd.getType() == "DVD");
    
    // Test 2: displayInfo
    std::string infoStr = "DVD: " + title + "\ndirector: " + director + "\nrating: " + rating;
    EXPECT_TRUE(dvd.getDisplayInfo() == infoStr);
    std::cout << "DisplayInfo() output:\n" << infoStr << std::endl;
    
    // Test 3: calculateLateFee
    double delta = 0.0001;
    double result = dvd.calculateLateFee(2);
    EXPECT_TRUE((result > 200.0 - delta) && (result < 200.0 + delta));
}

TEST(LibManagerTests, ManagerTests) {
      
    // Create objects: Book 1 & 2
    std::string title = "My Book Title";
    std::string id = "A01";
    int year = 1958;
    std::string author = "Aristotle";
    std::string isbn = "123456";
    int pages = 256;
    //auto rateProvider = std::make_shared<MarketRateProvider>(0.05);
    std::unique_ptr<Item> bookPtr1
        = std::make_unique<Book>(title, id, year, author, isbn, pages);  
    
    std::string title2 = "My 2nd Book Title";
    std::string id2 = "B02";
    int year2 = 1966;
    std::string author2 = "Plato";
    std::string isbn2 = "987654";
    int pages2 = 512; 
    std::unique_ptr<Item> bookPtr2 
        = std::make_unique<Book>(title2, id2, year2, author2, isbn2, pages2);   
    
    // Add books to libraryManager: 
    Library libMan("MyMan", 100); 
    libMan.addItem(bookPtr1);
    libMan.addItem(bookPtr2);
    
    // Test 1: 
    size_t nbrOfBooks = 2;
    size_t checkedOut = 0;
    EXPECT_EQ(libMan.getTotalItems(), nbrOfBooks);
    EXPECT_EQ(libMan.getAvailableCount(), nbrOfBooks);
    EXPECT_EQ(libMan.getCheckedOutCount(), checkedOut);
    
    // Test : find-functions: 
    Item* itemPtr = libMan.findItemById(id);
    EXPECT_EQ(itemPtr->getId(), id);
    
    itemPtr = libMan.findItemById("C01");
    EXPECT_EQ(itemPtr, nullptr);
    
    size_t numItems = 1;
    std::vector<Item*> items = libMan.findItemsByTitle("2nd");
    EXPECT_EQ(items.size(), numItems);
    std::cout << "Found: " << numItems << " items." << std::endl;
    
    numItems = 2;
    std::vector<Item*> items2 = libMan.findItemsByTitle("Title");
    EXPECT_EQ(items2.size(), numItems);
    std::cout << "Found: " << numItems << " items." << std::endl;
    
    numItems = 0;
    std::vector<Item*> items3 = libMan.findItemsByTitle("Lord of The Rings");
    EXPECT_EQ(items3.size(), numItems);
    std::cout << "Found: " << numItems << " items." << std::endl;
    
    EXPECT_TRUE(libMan.checkoutItem(id2));
    nbrOfBooks = 2;
    checkedOut = 1;
    size_t numAvailable = 1;
    EXPECT_EQ(libMan.getTotalItems(), nbrOfBooks);
    EXPECT_EQ(libMan.getAvailableCount(), numAvailable);
    EXPECT_EQ(libMan.getCheckedOutCount(), checkedOut);
    
    std::vector<Item*> checkedItems = libMan.getCheckedOutItems();
    EXPECT_EQ(checkedItems.size(), 1);
    
    // calculateTotalLateFees
    double delta = 0.0001;
    double result = libMan.calculateTotalLateFees(2);
    EXPECT_TRUE((result > 100.0 - delta) && (result < 100.0 + delta));
    
    EXPECT_TRUE(libMan.returnItem(id2));
    nbrOfBooks = 2;
    checkedOut = 0;
    numAvailable = 2;
    EXPECT_EQ(libMan.getTotalItems(), nbrOfBooks);
    EXPECT_EQ(libMan.getAvailableCount(), numAvailable);
    EXPECT_EQ(libMan.getCheckedOutCount(), checkedOut);
    
    std::vector<Item*> availableItems = libMan.getAvailableItems();
    EXPECT_EQ(availableItems.size(), 2);
    
    std::vector<Item*> checkedItems2 = libMan.getCheckedOutItems();
    EXPECT_EQ(checkedItems2.size(), 0);
    
    // calculateTotalLateFees
    result = libMan.calculateTotalLateFees(2);
    EXPECT_TRUE((result > 0.0 - delta) && (result < 0.0 + delta));
    
    /*double result = calculator.calculateCompoundInterest(100.0, 3);
    
    // This test fails due to inevitable round-off errors:
    //EXPECT_DOUBLE_EQ(result, 21.0);
    
    // This test will instead pass without errors: 
    double delta = 0.0001;
    EXPECT_TRUE((result > 21.0 - delta) && (result < 21.0 + delta));
    
    // portfolio sum test: 
    std::array<double, 2> investments = {50, 80};
    double result2 = calculator.calculatePortfolioValue(investments);
    EXPECT_TRUE((result2 > 130.0 - delta) && (result2 < 130.0 + delta));
    */
}

