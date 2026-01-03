create database EmployeeSystem;
use EmployeeSystem;


Create table EmpInfo( 
EmpId int not null,
ProfileImage mediumblob,
EmpName varchar(200) not null,
Designation varchar(200) not null,
JoiningDate date not null
);

select * from EmpInfo;
