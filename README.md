Project Title:

Travel Planner – Structured Programming Based Trip Management System

Course:

Object Oriented Programming (OOP)

Semester:

Fall 2025

Group Members:

Atif Sarfaraz (Roll No. BCSF24M523)

Abdullah Rashid (Roll No. BCSF24M524)

Abdur Rehman Arif (Roll No. BCSF24M526)

1. Project Overview

This project is a Travel Planner / Trip Management System developed using Structured Programming concepts in C++, following the requirement of not using classes and implementing everything using global functions, arrays, dynamic memory allocation, and structs without member functions.

The system allows the user to create and manage multiple trips, each containing:

Trip information (name, dates, budget)

Destinations with individual costs

Packing lists with packing status

Automatic cost calculation

Saving and loading data using text files and binary files

This project is intentionally structured so it can be easily converted into an OOP project later.

2. Features Implemented

A. Trip Management

Add new trip

Remove existing trip

Edit trip details

Display single trip

List all trips

Search trip by name (exact + partial match)

Automatically calculate estimated cost

Check if a trip is under/over budget

B. Destination Management

Add destination

Edit destination (name or cost)

Remove destination

List all destinations in a trip

Search destination by name

Auto-recalculate estimated cost

Dynamic memory allocation for arrays of destinations

C. Packing List Management

Add item to packing list

Remove item

Edit item

Mark item as packed / unpacked

Show packing list of a trip

Show packing lists of all trips

Dynamic memory allocation for packing items

D. File Handling

Save to Text File

All trips stored in readable format

Load from Text File

Reconstructs all arrays dynamically

Save to Binary File

Load from Binary File

Complete restoration of stored trips


3. Project Structure (Functional Sections)
1. Trip Functions (Core Module)

addTrip(), removeTrip(), editTrip(), displayTrip()

listAllTrips(), searchTripByName()

calculateEstimatedCost(), isWithinBudget()

2. Destination Functions

addDestination(), removeDestination(), editDestination()

listDestinations(), searchDestination()

Helpers for array resizing and index validation

3. Packing List Functions

addPackingItem(), removePackingItem(), editPackingItem()

markPacked(), specificPackingList(), allPackingLists()

4. File Handling

saveToTextFile(), loadFromTextFile()

saveToBinaryFile(), loadFromBinaryFile()

5. Main Menu

Entire program runs through if-else menu

Submenus for Destinations and Packing Lists

