
USE henrybooks;

-- 1. List all of the authors’ first and last names in alphabetical order by first name.
SELECT AuthorFirst, AuthorLast FROM Author ORDER BY AuthorFirst;

-- 2. List all of the cities that have a publisher located in them. List each of the cities only once.
SELECT DISTINCT City FROM Publisher;

-- 3. Show how many book titles exist in the database.
SELECT COUNT(*) AS NumberOfBooks FROM Book;

-- 4. List the names of all of the branches along with the total number of books on hand at each of those branches.
SELECT BranchName, SUM(OnHand) AS TotalBooksOnHand FROM Branch
INNER JOIN Inventory ON Branch.BranchNum = Inventory.BranchNum
GROUP BY BranchName;

-- 5. Show the number of employees at each branch 
SELECT BranchName, NumEmployees FROM Branch;

-- 6. List the titles of all of the books written by Stephen King 
SELECT Title FROM Book
JOIN Wrote ON Book.BookCode = Wrote.BookCode
JOIN Author ON Wrote.AuthorNum = Author.AuthorNum
WHERE AuthorFirst = 'Stephen' AND AuthorLast = 'King';

-- 7. List the title type and price for all of the paperback books.
SELECT Title, Type, Price FROM Book WHERE Paperback = 'Y';

-- 8. Show the names of all of the branches that have at least one book with ten or more copies on hand.
SELECT BranchName FROM Branch
JOIN Inventory ON Branch.BranchNum = Inventory.BranchNum
WHERE OnHand >= 10
GROUP BY BranchName;

-- 9. List the title and the full name of the author for each book in reverse alphabetical order by title.
SELECT Book.Title, Author.AuthorFirst, Author.AuthorLast FROM Book
JOIN Wrote ON Book.BookCode = Wrote.BookCode
JOIN Author ON Wrote.AuthorNum = Author.AuthorNum
ORDER BY Book.Title DESC;

-- 10. List all of publishers by name along with how many books each of those publishers has published.
SELECT PublisherName, COUNT(*) AS NumberOfBooksPublished FROM Publisher
JOIN Book ON Publisher.PublisherCode = Book.PublisherCode
GROUP BY PublisherName;

-- 11. Show the number of books that cost less than $10.00.
SELECT COUNT(*) AS NumberOfBooksUnder10 FROM Book WHERE Price < 10.00;

-- 12. List the last name for all of the authors published by Simon and Schuster.
SELECT DISTINCT AuthorLast FROM Author
JOIN Wrote ON Author.AuthorNum = Wrote.AuthorNum
JOIN Book ON Wrote.BookCode = Book.BookCode
JOIN Publisher ON Book.PublisherCode = Publisher.PublisherCode
WHERE PublisherName = 'Simon and Schuster';

-- 13. Show a list with all the types of books and how many books there are for each of them.
SELECT Type, COUNT(*) AS NumberOfBooks FROM Book GROUP BY Type;

-- 14. Show the number of books on hand at the Brentwood location 
SELECT SUM(OnHand) AS NumberOfBooksAtBrentwood FROM Inventory
JOIN Branch ON Inventory.BranchNum = Branch.BranchNum
WHERE BranchName = 'Brentwood';

-- 15. List all of the branch locations along with the number of employees and the number of books on hand at each of those branches.
SELECT Branch.BranchName, Branch.NumEmployees, SUM(Inventory.OnHand) AS TotalBooksOnHand FROM Branch
LEFT JOIN Inventory ON Branch.BranchNum = Inventory.BranchNum
GROUP BY Branch.BranchName;

-- 16. List the titles of all of the books which have a sequence number of one. Use a subquery to do it.
SELECT Title FROM Book WHERE BookCode IN (SELECT BookCode FROM Wrote WHERE Sequence = 1);

-- 17. List all of the publishers whose name begins with “T”.
SELECT PublisherName FROM Publisher WHERE PublisherName LIKE 'T%';

-- 18. List all of the information pertaining to authors that have a double-L in their name (“ll”).
SELECT * FROM Author WHERE AuthorLast LIKE '%ll%' OR AuthorFirst LIKE '%ll%';

-- 19. List all of the book titles that have a book code of 079x, 138x, or 669x.
SELECT Title FROM Book WHERE BookCode LIKE '079%' OR BookCode LIKE '138%' OR BookCode LIKE '669%';

-- 20. Show the titles of all the books along with their author’s last name and the name of the publisher sorted in alphabetical order by the publisher’s name.
SELECT Book.Title, Author.AuthorLast, Publisher.PublisherName FROM Book
INNER JOIN Wrote ON Book.BookCode = Wrote.BookCode
INNER JOIN Author ON Wrote.AuthorNum = Author.AuthorNum
INNER JOIN Publisher ON Book.PublisherCode = Publisher.PublisherCode
ORDER BY Publisher.PublisherName;
