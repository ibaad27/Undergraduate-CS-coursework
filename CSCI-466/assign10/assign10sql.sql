--create tables
CREATE TABLE S(
 S VARCHAR(2) primary key,
 SNAME char(10) NOT NULL,
 STATUS int(2) NOT NULL,
 CITY char(15) NOT NULL
);
CREATE TABLE P(
 P VARCHAR(2) primary key,
 PNAME char(10) NOT NULL,
 COLOR char(10) NOT NULL,
 WEIGHT int(2) NOT NULL
);
CREATE TABLE SP(
 S VARCHAR(2) NOT NULL,
 P VARCHAR(2) NOT NULL,
 QTY int(3) NOT NULL,
 foreign key(S) references S(S),
 foreign key(P) references P(P)
);
--insert values
INSERT INTO S VALUES('S1', 'Smith', '20', 'London');
INSERT INTO S VALUES('S2', 'Jones', '10', 'Paris');
INSERT INTO S VALUES('S3', 'Blake', '30', 'Paris');
INSERT INTO S VALUES('S4', 'Clark', '20', 'London');
INSERT INTO S VALUES('S5', 'Adams', '30', 'Athens');
INSERT INTO P VALUES('P1', 'Nut', 'Red', '12');
INSERT INTO P VALUES('P2', 'Bolt', 'Green', '17');
INSERT INTO P VALUES('P3', 'Screw', 'Blue', '17');
INSERT INTO P VALUES('P4', 'Screw', 'Red', '14');
INSERT INTO P VALUES('P5', 'Cam', 'Blue', '12');
INSERT INTO P VALUES('P6', 'Cog', 'Red', '19');
INSERT INTO SP VALUES('S1', 'P1', '300');
INSERT INTO SP VALUES('S1', 'P2', '200');
INSERT INTO SP VALUES('S1', 'P3', '400');
INSERT INTO SP VALUES('S1', 'P4', '200');
INSERT INTO SP VALUES('S1', 'P5', '100');
INSERT INTO SP VALUES('S1', 'P6', '100');
INSERT INTO SP VALUES('S2', 'P1', '300');
INSERT INTO SP VALUES('S2', 'P2', '400');
INSERT INTO SP VALUES('S3', 'P2', '200');
INSERT INTO SP VALUES('S4', 'P2', '200');
INSERT INTO SP VALUES('S4', 'P4', '300');
INSERT INTO SP VALUES('S4', 'P5', '400');