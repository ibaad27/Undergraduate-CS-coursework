--Syed Mohammed Ibaad Ul Haq 
-- Assignment 7 Section 2

-- 1. Select the BabyName database.
USE BabyName;

-- 2. List all of the tables that are present in the database. 
SHOW TABLES;

-- 3. Show all of the names from your birth year. Each name must be shown only once.
SELECT DISTINCT name, year FROM BabyName WHERE year='2003';

-- 4 Show all of the columns and their types for each table in the database.
DESCRIBE BabyName;

-- 5. List how many unique names there are in each location.
SELECT DISTINCT name, place FROM BabyName;

-- 6. Show all of the years (once only) where your first name appears.
SELECT DISTINCT name, year FROM BabyName WHERE name='Chad';

-- 7. Display the most popular male and female names from the year 1984. 
SELECT * FROM BabyName WHERE count=(SELECT MAX(count) FROM BabyName WHERE year='1984' AND gender='F') 
UNION 
SELECT * FROM BabyName WHERE count=(SELECT MAX(count) FROM BabyName WHERE year='1984' AND gender='M');

-- 8. Show all the information available about names similar to your name (or the one you adopted from above), sorted in alphabetical order by
-- name,then, within that, by count, and finally, by the year. 
SELECT name, year FROM BabyName WHERE name LIKE SOUNDEX('Chad') ORDER BY name, count DESC, year DESC;

-- 9. Show how many unique names there were in the year 1947.
SELECT COUNT(DISTINCT name) FROM BabyName WHERE year='1947';

-- 10. Show the number of rows that exist in the table.
SELECT COUNT(*) FROM BabyName;

-- 11. Show how many names are in the table for each sex from the year 1971. 
SELECT gender, COUNT(DISTINCT name) FROM BabyName GROUP BY gender;

-- 12. Show a table with a column called “First Letter” that contains one row for each letter a name starts with, and another column named
--“Frequency” that contains how many unique names begin with each of those letters.

SELECT DISTINCT SUBSTR(name, 1, 1) AS `First Letter`, COUNT(DISTINCT name) AS `Frequency` FROM BabyName GROUP BY `First Letter`;
