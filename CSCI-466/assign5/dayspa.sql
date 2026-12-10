-- employees table
CREATE TABLE Employees (
 Employee_ID INT PRIMARY KEY,
 Pay_Rate DECIMAL(10, 2) NOT NULL,
 Job_Title VARCHAR(200) NOT NULL,
 Specialty VARCHAR(200) NOT NULL,
 Physical_Address VARCHAR(200) NOT NULL,
 Email VARCHAR(200) NOT NULL,
 Name VARCHAR(200) NOT NULL,
 Schedule VARCHAR(200)
);

-- service table
CREATE TABLE Service (
 Service_ID INT PRIMARY KEY,
 Type VARCHAR(200) NOT NULL,
 Pricr DECIMAL(10, 2)
);

-- client table
CREATE TABLE Client (
 Client_ID INT PRIMARY KEY,
 Name VARCHAR(200),
 Phone_Number VARCHAR(10) NOT NULL,
 Physical_Address VARCHAR(200) NOT NULL,
 Email VARCHAR(200) NOT NULL,
 Employee_ID INT NOT NULL,
 FOREIGN KEY (Employee_ID) REFERENCES Employees(Employee_ID)
);

-- appointment table
CREATE TABLE Appointment (
 Appointment_ID INT PRIMARY KEY,
 Employee INT NOT NULL,
 Service INT NOT NULL,
 Date DATE NOT NULL,
 Time TIME NOT NULL,
 Client_ID INT NOT NULL,
 Employee_ID INT NOT NULL,
 FOREIGN KEY (Employee) REFERENCES Employees(Employee_ID),
 FOREIGN KEY (Service) REFERENCES Service(Service_ID),
 FOREIGN KEY (Client_ID) REFERENCES Client(Client_ID),
 FOREIGN KEY (Employee_ID) REFERENCES Employees(Employee_ID)
);

-- Employee_Service table for m, m relationship
CREATE TABLE Employee_Service (
 Employee_ID INT NOT NULL,
 Service_ID INT NOT NULL,
 FOREIGN KEY (Employee_ID) REFERENCES Employees(Employee_ID),
 FOREIGN KEY (Service_ID) REFERENCES Service(Service_ID)
);