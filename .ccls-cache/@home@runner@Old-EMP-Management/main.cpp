    /************************************************************************************************ 
    Welcome to my program! I did this on a Mac, so hope the "clear screen function" and other custom functions operate properly.
    ************************************************************************************************/


    /*Rubric:
    Writing a Program that keeps track of employees at a Company. Create 3 types of users: Human Resources, Management, General Employee_files. Human Resources have the ability to: add, view, search, modify, and delete employees. Management can only: search and view employees. General Employee can only: view their own profile

    1. Implement a Base Employee class that will be defined for each employee type or function

    2. Implement a login feature, which determines what functions are accessible to the employee

    3. Make the program interactive. At minimum, a login screen and menu screen will be used. Input should be validated for correct login credentials

    4. Functions and classes should be used to produce readable, reusable code. Library functions and user-defined functions should be used where appropriate

    5.The program will be well-commented/documented, including a comment block at the top of the document (document header comment) as well as line comments
    */




    #include <iostream> //for input/output capability
    #include <fstream> //for file access
    #include <string> //to use strings
    #include <cstdlib> //for exit()
    #include <vector> // to use vectors
    #include <limits> // to use cin.ignore(numeric_limits<streamsize>::max(),'\n');
    #include <chrono> // to use sleep_for()
    #include <thread> // to use sleep_for()
    using namespace std;
    using namespace std::this_thread; // also to use sleep_for()
    using namespace std::chrono; // also to use sleep_for()



    int logIn();
    int empty_int(int entry);
    void clearScreen();
    void main_menu();
    void modify_employee();
    void firstUser();
    void clear_input();
    bool first_execution();
    bool valid_number(string input);
    int log_off();
    string valid_input();
    string choose_role();
    string empty_string(string entry);
    vector<string> file_to_vector(string fileName);





    /*
    ----------------------------------------
    Classes
    ----------------------------------------
    */    


    class Employee //Creates base Employee class
    {
        public: 

            int employee_menu(); // Outputs employee specific menu options
            void employee_profile(); // Views their profile

    };



    class Management_Employee : virtual Employee // Creates Manager that inherits Employee
    {
        public:

            int manager_menu(); // Gives user both Manager & Employee menu options
            void search_employees(); // Lists all employees under Employee_files.txt
            void view_employee(); // Views a specific employee
    };



    class HR_Employee : public Management_Employee, public virtual Employee // Creates HR Employee that inherits Manager and Employee 
    {
        public: 
            int HR_menu(); // Gives User all Menu options available
            void add_employee(); // Adds an employee to Employee_files.txt
            void modify_employee(); // Modifies an existing Employee
            void delete_employee(); // Deletes an existing Employee

    };


    /* 
    Main Code
    */

    int main(){

        int exit; //the logoff variable from the different menus

        while (true){ //While loop to continue the logIn() function if someone logs off
            first_execution(); //Will be executing if no txt files exist
            if (first_execution()){
                firstUser();
                HR_Employee first_user;
            }

            //If logIn() is successfull, the following code assigns the user their respective menus based on their usertype.
            int result = logIn();  
            if (result == 1)
            {
                HR_Employee user1;
                clearScreen();
                exit = user1.HR_menu();

            }

            else if (result == 2)
            {
                Management_Employee user2;
                clearScreen();
                exit = user2.manager_menu();
            }

            else if (result == 3)
            {
                Employee user3;
                clearScreen();
                exit = user3.employee_menu();
            }

            if (exit)
                break;
        }
        return 0;
    }




    /*
    ------------------------------------------------------------
                       Class Methods
    ------------------------------------------------------------
    */    



    // Initializes the employee menu using switch cases and keeps going until log_off() returns 1 and exits the keep_going loop
    int Employee::employee_menu(){
        bool keep_going = true; 
        int input, logOff;
        while (keep_going)
        {
            clear_input();
            clearScreen();

            cout << "\n\t\tEMPLOYEE MENU\n\n" << endl;
            cout << "What would you like to do?" << endl;
            cout << "[1] View your profile" << endl;
            cout << "[2] Log off" << endl;
            cout << "\n\nPlease enter selection: ";
            cout << "->";
            cin >> input;

            switch(input)
            {

                case 1: 
                    employee_profile();
                    main_menu();
                    break;

                case 2:
                    logOff = log_off();
                    if (logOff == 1){
                        keep_going = false;
                    }
                    break;

                default:
                    cout << "Invalid selection...please try again: ";
                    sleep_for(seconds(1));
            }

        }
        return 0;
    }


    // Same as the employee menu, but allows them to view all and individual employees
    int Management_Employee::manager_menu(){  
        bool keep_going = true;
        int input, logOff;
        while (keep_going)
        {
            clear_input();
            clearScreen();

            cout << "\n\t\tMANAGER MENU\n\n" << endl;
            cout << "What would you like to do?" << endl;
            cout << "[1] View your profile" << endl;
            cout << "[2] View all employees" << endl;
            cout << "[3] View individual employee" << endl;
            cout << "[4] Log off" << endl;
            cout << "\n\nPlease enter selection: ";
            cout << "->";
            cin >> input;

            switch(input)
            {

                case 1: 
                    employee_profile();
                    main_menu();
                    break;

                case 2:
                    search_employees();
                    main_menu();
                    break;

                case 3:
                    view_employee();
                    main_menu();
                    break;

                case 4:
                    logOff = log_off();
                    if (logOff == 1){
                        keep_going = false;
                    }
                    break;

                default:
                    cout << "Invalid selection...please try again: ";
                    sleep_for(seconds(1));
            }

        }
        return 0;
    }


    // HR menu can do all! 
    int HR_Employee::HR_menu(){
        bool keep_going = true; 
        char another;
        int input, logOff;

        while (keep_going)
        {

            clear_input();
            clearScreen();



            cout << "\n\t\tHR EMPLOYEE MENU\n\n" << endl;
            cout << "What would you like to do?" << endl;
            cout << "[1] View your profile" << endl;
            cout << "[2] View all employees" << endl;
            cout << "[3] View individual employee" << endl;
            cout << "[4] Add an employee" << endl;
            cout << "[5] Modify employee" << endl;
            cout << "[6] Delete employee" << endl;
            cout << "[7] Log off" << endl;
            cout << "\n\nPlease enter selection: " << endl;
            cout << "->";
            cin >> input;


            switch(input)
            {

                case 1:
                    employee_profile();
                    main_menu();
                    break;

                case 2:
                    search_employees();
                    main_menu();
                    break;

                case 3:
                    view_employee();
                    main_menu();
                    break;

                case 4: // Special case that will add employees until the user does not type in y or Y

                    do{

                        add_employee();
                        cout << "Would you like to add another? [Y or N]" << endl;
                        cout << "->";
                        cin >> another;

                    }while (another == 'y' || another == 'Y');  

                    main_menu();
                    break;

                case 5:

                    modify_employee();
                    main_menu();
                    break;

                case 6:

                    delete_employee();
                    main_menu();
                    break;

                case 7:
                    clearScreen();
                    logOff = log_off();
                    if (logOff == 1){
                        keep_going = false;
                    }
                    break;

                default:
                    cout << "Invalid selection...please try again: \n\n";
                    sleep_for(seconds(1));

            }       
        }
        return 0;
    }



    // Build employee profile to display from reading the current_user.txt
    void Employee::employee_profile(){
        clearScreen();
        string uName, uPass, uFN, uLN, iD, role;
        fstream userFile;
        userFile.open("Current_user.txt", ios::in);
        userFile >> uName >> uPass >> uFN >> uLN >> iD >> role;

        cout << "Your Profile: \n" << endl;
        cout << "Username: " << uName << endl;
        cout << "Password: " << uPass << endl; 
        cout << "First Name: " << uFN << endl;
        cout << "Last Name: " << uLN << endl;
        cout << "Employee ID #: " << iD << endl;
        cout << "Job Role: " << role << endl;

        userFile.close();
    }



    //Outputs all the employees in the Employee_files.txt database by reading each line of the file and assigning values to each string separated by a space
    void Management_Employee::search_employees(){
        clearScreen();
        string uN, pW, fN, lN, iD, role;

        cout << "Searching Employees...\n";
        cout << "------------------------------------" << endl;
        cout << "First Name | Last Name |  ID  | Role" << endl;
        cout << "------------------------------------" << endl;

        fstream read_file;
        read_file.open("Employee_files.txt", ios::in);
        while(read_file >> uN >> pW >> fN >> lN >> iD >> role){

            cout << fN << "    | " << lN << "     | " << iD << " | " << role << endl;
        }
        read_file.close();

    }


    // Views a specific employee if a correct user ID is entered, and gives the user 3 attempts to do so just in case they forget the correct one
    void Management_Employee::view_employee(){
        clearScreen();
        string uN, pW, fN, lN, iD, role;
        string input;
        int menu_choice;
        int attempts = 3;
        bool valid = false;

        cout << "View Individual Employee\n\n";
        cout << "To view a specific Employee...press [1]" << endl;
        cout << "To go back to the Main Menu...press [2]" << endl;
        cout << "->";
        cin >> menu_choice;

        if (menu_choice == 2){
            valid = true;
        }

        if (menu_choice == 1){

            while(!valid){

                clear_input();
                clearScreen();

                fstream read_file;
                read_file.open("Employee_files.txt", ios::in);

                cout << "Attempts remaining: " << attempts << endl;
                cout << "Enter Employee ID:" << endl;
                cout << "->";
                cin >> input;

                while (read_file >> uN >> pW >> fN >> lN >> iD >> role){

                    if (input == iD){
                        valid = true;
                        clearScreen();
                        cout << "Their Profile: \n" << endl;
                        cout << "First Name: " << fN << endl;
                        cout << "Last Name: " << lN << endl;
                        cout << "Employee ID #: " << iD << endl;
                        cout << "Job Role: " << role << endl;
                    }
                    else if (read_file.eof()) {
                        cout << "Invalid ID input. ";
                        sleep_for(seconds(1));
                        view_employee();   
                    }
                    else if (attempts == 1){
                        valid = true;
                    }
                }
                attempts = attempts - 1;
                read_file.close();
            }   

        }
    }


    // Adds employee to the Employee_files.txt, and validates the chosen ID to be unique and numeral of 4 numbers or less.
    void HR_Employee::add_employee(){
        clearScreen();
        string username, password, firstName, lastName, eID, userType;


        cout << "-------------------------" << endl;
        cout << "Register a new Employee:" << endl;
        cout << "-------------------------\n\n" << endl;
        cout << "---------------------------------------" << endl;
        cout << "Choose for them a temporary username: " << endl;
        cout << "->";
        cin >> username;
        cout << "---------------------------------------" << endl;
        cout << "Choose for them a temporary password: " << endl;
        cout << "->";
        cin >> password;
        cout << "---------------------------------------" << endl;
        cout << "Enter their First Name: " << endl;
        cout << "->";
        cin >> firstName;
        cout << "---------------------------------------" << endl;
        cout << "Enter their Last Name: " << endl;
        cout << "->";
        cin >> lastName;

        // valid_input() will figure out if the input is; a number less than 4 digits and if it has been used or not
        eID = valid_input();

        // choose_role() is my main source of choosing which menu is outputted when user logs in. I didn't want the user to type the role they wanted the employee to be so i chose to make them select a number 1/2/3 for HR, MGMT, and EMP respectively
        userType = choose_role();

        // Write new employee to the files
        ofstream file;
        file.open("Employee_files.txt", ios::app | ios::out);

        file << ' ' << username << ' ' << password << ' ' << firstName 
                    << ' ' << lastName << ' ' << eID << ' ' << userType << endl;

        file.close();

        cout << "Registration successful!" << endl;

    }






    void HR_Employee::modify_employee(){ // Modifying everything but username and password because that's personal to the employee.

        clearScreen();

        string text, uN, pW, fN, lN, iD, role;
        string input, line, confirm;
        string new_first, new_last, new_ID, new_role, new_file_line;
        int counter = 0;
        bool valid = false;

        vector<string> lines = file_to_vector("Employee_files");




        // open employee file
        // make a vector storing each line of employee file
        // make a counting variable to count the number of loops till the ID is found
        // stop the counting variable once found
        // close file
        // get the user's input for new info except their original username and password
        // concatonate the user info into 1 line
        // open the employee files again with ofstream userFile("Current_user.txt"); to overwrite / truncate
        // rewrite the new user info into the counter position in the vector
        // rewrite the file using the vector


        fstream read_file_again;
        read_file_again.open("Employee_files.txt", ios::in);


        while(valid == false){

            clear_input();
            clearScreen();

            cout << "To Modify Employee, enter their ID:" << endl;
            cout << "->";
            cin >> input;
            while (read_file_again >> uN >> pW >> fN >> lN >> iD >> role){
                if (input == iD){

                    cout << "Their Profile: \n" << endl;
                    cout << "First Name: " << fN << endl;
                    cout << "Last Name: " << lN << endl;
                    cout << "Employee ID #: " << iD << endl;
                    cout << "Job Role: " << role << endl;
                    cout << "\nIs this the Employee you meant? [Y] or [N]" << endl;
                    cout << "->";
                    cin >> confirm;
                    if (confirm == "y" || confirm == "Y"){
                        valid = true;
                        break;
                    }
                    else {

                        counter = 0;
                        lines.clear();
                        modify_employee();

                    }
                }
                else if (read_file_again.eof()) {
                    cout << "Invalid ID input. ";
                    counter = 0;
                }
                else {
                    counter+=1;
                }
            }
        }
        read_file_again.close();

        clearScreen();

        cout << "-------------------------------------------------------" << endl;
        cout << "Modifying Employee: " << fN << ' ' << lN << endl;
        cout << "-------------------------------------------------------\n\n\n" << endl;

        cout << "---------------------------------------" << endl;
        cout << "First Name: ";
        cin >> new_first;

        cout << "---------------------------------------" << endl;
        cout << "Last Name: ";
        cin >> new_last;
        new_ID = valid_input();
        new_role = choose_role();

        new_file_line = ' ' + uN + ' ' + pW + ' ' + new_first + ' ' 
                        + new_last + ' ' + new_ID + ' ' + new_role;



        // Check if the Employee being modified is the Current User so we can update the Current_user.txt file

        string current_uName, current_uPass, current_uFN, current_uLN, current_ID, current_role;
        fstream userFile;
        userFile.open("Current_user.txt", ios::in);
        userFile >> current_uName >> current_uPass >> current_uFN >> current_uLN >> current_ID >> current_role;
        userFile.close();

        if (current_ID == input){
            ofstream update_file1("Current_user.txt");
            update_file1 << new_file_line << endl;
            update_file1.close();
        }

        // Update the Employee_files.txt with the new modified employee

        ofstream update_file2("Employee_files.txt");

        for (int i = 0; i < lines.size(); i++)


            if (i == counter){
                update_file2 << new_file_line << endl; 
            }
            else { 
                update_file2 << lines[i] << endl;
            }

        update_file2.close();
        cout << "Modification Successful!" << endl;

    }


    // Operates the same as modify_employee() with using a vector, except this time we use the counter variable to know which vector element to .erase(), then we rewrite the file, thus deleting the chosen employee
    void HR_Employee::delete_employee(){
        clearScreen();

        string text, uN, pW, fN, lN, iD, role;
        string input, line, confirm;
        string new_first, new_last, new_ID, new_role, new_file_line;
        int counter = 0;
        bool valid = false;

        vector<string> lines = file_to_vector("Employee_files");

        fstream read_file_again;
        read_file_again.open("Employee_files.txt", ios::in);


        while(!valid){

            clearScreen();
            clear_input();

            cout << "To Delete Employee, enter their ID:" << endl;
            cout << "->";
            cin >> input;
            while (read_file_again >> uN >> pW >> fN >> lN >> iD >> role){
                if (input == iD){

                    clearScreen();
                    cout << "Their Profile: \n" << endl;
                    cout << "First Name: " << fN << endl;
                    cout << "Last Name: " << lN << endl;
                    cout << "Employee ID #: " << iD << endl;
                    cout << "Job Role: " << role << endl;
                    cout << "\nIs this the Employee you meant? [Y] or [N]" << endl;
                    cin >> confirm;
                    if (confirm == "y" || confirm == "Y"){
                        valid = true;
                        break;
                    }
                    else {

                        counter = 0;
                        lines.clear();
                        delete_employee();

                    }
                }
                else if (read_file_again.eof()) {
                    cout << "Invalid ID input. ";
                    counter = 0;
                }
                else {
                    counter+=1;
                }
            }
        }
        read_file_again.close();

        // erase the counter element because it contains the user's selected Employee info
        lines.erase(lines.begin() + counter);


        ofstream update_file("Employee_files.txt");

        for (int i = 0; i < lines.size(); i++)
            update_file << lines[i] << endl;


        update_file.close();
        cout << "Deletion Successful!" << endl;


    }



    /*
    ----------------------------------------
    Custom Functions
    ----------------------------------------
    */    

    // Checks if it's the first time the program is executing by trying to open Employee_files.txt, and executes if it is true, returning the bool value
    bool first_execution(){
        bool first_execution = true;
        fstream file;
        file.open("Employee_files.txt");
        if (!file){
            first_execution = true;
        } else{
            first_execution = false;
        }
        file.close();
        return first_execution;
    }




    // Establishes the first HR user 
    void firstUser(){
        string username, password, firstName, lastName, eID, userType;
        int emp_ID;
        bool validID = false;
        userType = "HR";
        cout << "-------------------------------------------------------------------" << endl;
        cout << "Welcome! Register the first User with a new Username and Password:" << endl;
        cout << "-------------------------------------------------------------------\n\n\n" << endl;

        cout << "------------------------" << endl;
        cout << "Choose a username: " << endl;
        cout << "------------------------" << endl;
        cin >> username;
        cout << "------------------------" << endl;
        cout << "Choose a password: " << endl;
        cout << "------------------------" << endl;
        cin >> password;
        cout << "------------------------" << endl;
        cout << "Enter your First Name: " << endl;
        cout << "------------------------" << endl;
        cin >> firstName;
        cout << "------------------------" << endl;
        cout << "Enter your Last Name: " << endl;
        cout << "------------------------" << endl;
        cin >> lastName;

        while (validID == false)
        {
            cout << "---------------------------------------------" << endl;
            cout << "Enter an Employee ID number [Max 4 digits]: " << endl;
            cout << "---------------------------------------------" << endl;
            cin >> emp_ID;
            if (emp_ID < 1 || emp_ID > 10000)
            {
                cout << "---------------------------" << endl;
                cout << "Invalid number...try again" << endl;
                cout << "---------------------------" << endl;
            }
            else
            {
                eID = to_string(emp_ID);
                validID = true;    
            }
        }
        ofstream file;
        file.open("Employee_files.txt", ios::app | ios::out);
        file << ' ' << username << ' ' << password << ' ' << firstName 
                    << ' ' << lastName << ' ' << eID << ' ' << userType << endl;
        file.close();

        cout << "-------------------------" << endl;
        cout << "Registration successful!" << endl;
        cout << "-------------------------" << endl;
        sleep_for(seconds(2));
        clearScreen();

    }





    int logIn(){

    /* Log in function

    1. Take username and password
    2. Compare with Employee_files.txt
    3. if the user_type is HR/MGMT/EMP the main() function will create object and run the respective menu.
    4. Validates correct credentials that are case-sensitive

    */
        string userName, password, firstName, lastName, eID, userType;
        string inputName, inputPassword;
        bool valid_login = false;

        cout << "\t\t\t---------------------------" << endl;
        cout << "\t\t\tEmployee Management System" << endl;
        cout << "\t\t\t---------------------------\n\n" << endl;
        cout << "------------------------" << endl;
        cout << "Login to get started..." << endl;
        cout << "------------------------" << endl;
        cout << "\nEnter a username: ";
        cin >> inputName;
        cout << "Enter password: ";
        cin >> inputPassword;

        ifstream read("Employee_files.txt");

        while (!valid_login)
        {
            read >> userName >> password >> firstName >> lastName >> eID >> userType;

            empty_string(inputName);
            empty_string(inputPassword);

            if (userName == inputName && password == inputPassword)
            {
                valid_login = true;

                ofstream userFile("Current_user.txt");
                userFile << ' ' << userName << ' ' << password << ' ' << firstName 
                        << ' ' << lastName << ' ' << eID << ' ' << userType << endl;
                userFile.close();
                if (userType == "HR")
                {
                    return 1;
                }

                else if (userType == "MGMT")
                {
                    return 2;
                }

                else if (userType == "EMP")
                {
                    return 3;
                }
            }



            else if (read.eof())
            {
                clearScreen();
                cout << "-----------------------------------" << endl;
                cout << "Unable to login...please try again." << endl;
                cout << "-----------------------------------\n\n" << endl;
                read.close();
                main();
            }

        }
        read.close();
        return 0;
    }




    // My solution for just having the user press enter to go back to their respective menu
    void main_menu(){

        cout << "\n---------------------------------------" << endl;
        cout << "Press Enter for Main Menu" << endl;
        cout << "---------------------------------------" << endl;
        cin.ignore( std::numeric_limits <std::streamsize> ::max(), '\n' );


    }




    // Function to clear the screen 
    void clearScreen(){ 
        cout << "\033[2J\033[0;0H";
    }

    // Clears the input when validating user inputs 
    void clear_input(){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');   
    }

    // My solution for errors when family would try to press enter a bunch of times, I was having trouble with the input being stored correctly 
    string empty_string(string entry){
        string input;
        input = entry;
        if (input.empty()){
        cin.ignore('\n');
        }

        return input;
    }

    // Same as above but for numbers
    int empty_int(int entry){
        int input;
        input = entry;
        if (input == 0){
            cin.ignore('\n');
        }
        return input;
    }

    // This was originally in the valid_input() function, but it kept giving me issues with having 2 for-loops under a while loop, so I separated them and it works better. Meant to read each character from the string integer inputted and determine if it is a number or not. Also makes sure it is 4 or less characters
    bool valid_number(string input){
        bool valid = true;
        string choice = input;
        for (int i = 0; i < 4; i++)
            if (!isdigit(choice[i]) || choice.length() > 4){
                clearScreen();
                cout << "------------------------------------------" << endl;
                cout << "Must enter a NUMBER of 4 digits or less" << endl; 
                cout << "------------------------------------------\n" << endl;
                valid = false;
                break;
            }
    return valid;
    }


    // Validates new ID's being assigned
    string valid_input(){
        /*
        Making a vector to store existing IDs to the valid new ID inputted by User
        */
        string uN, pW, fN, lN, iD, uT;
        vector<string> iDnumbers;

        fstream read_file;
        read_file.open("Employee_files.txt", ios::in);
        while(read_file >> uN >> pW >> fN >> lN >> iD >> uT)
            iDnumbers.push_back(iD);
        read_file.close();    
        /*
        End of vector storing
        */

        string choice;
        bool valid = false;
        bool flag = false;

        while(valid == false){

            clear_input();
            flag = false;
            cout << "-------------------------------------------------------" << endl;
            cout << "Enter an Employee ID number for them [Max 4 digits]: " << endl;
            cin >> choice;
            bool valid_choice = valid_number(choice);

            if (valid_choice){

                for (int i = 0; i < iDnumbers.size(); i++)
                    if(choice == iDnumbers[i]){

                    flag = true;
                    clearScreen();
                    cout << "------------------------------------------" << endl;
                    cout << "ID already exists...please try again" << endl;
                    cout << "------------------------------------------" << endl;
                    break;  
                    }
                if (!flag) {
                    valid = true;
                }
            }
        }
        iDnumbers.clear();
        return choice;
    }

    // Prompts the user if they are sure if they want to log off or not. If so, we return to the main() function and prompt the user to login again.
    int log_off(){
        int input;
        bool log_off = false;
        while (log_off == false){

            clear_input();
            clearScreen();

            cout << "Are you sure you want to log off?" << endl;
            cout << "If YES, enter [1]" << endl;
            cout << "If NO, enter [2] to go back to MAIN MENU." << endl;
            cin >> input;
            if (input == 1){
                log_off = true;

                cout << "\n\nSuccessfully Logged off." << endl;
                sleep_for(seconds(2));
                clearScreen();
                break;
            }
            else if (input == 2){
                clearScreen();
                log_off = true;
                break;
            }    
            else{

                cout << "Invalid Entry...enter [1] or [2]\n" << endl;
                sleep_for(seconds(2));
            }
        }
        return input;
    }


    // Cleaned up the modify and delete employee methods by separating this section with those two. It reads each line of the Employee_files and turns it into a vector with each line being a different element
    vector<string> file_to_vector(string fileName){    

        fstream read_file;
        vector<string> lines;
        string line;

        read_file.open(fileName + ".txt", ios::in);

        while (getline(read_file, line)){
            lines.push_back(line);
        }
        read_file.close();
        return lines;
    }


    // I wanted a clear way to assign employees roles by prompting the user to use numbers rather than typing the userType
    string choose_role(){

        string userType;
        int input;
        bool validType = false;
        while (validType == false){

            cout << "-------------------------------------------------------" << endl;
            cout << "Enter their job role to enable respective privileges" << endl;
            cout << "[1] HR Employee" << endl;
            cout << "[2] Management Employee" << endl;
            cout << "[3] Regular Employee" << endl;
            cout << "-------------------------------------------------------" << endl;
            cin >> input;

            switch (input){

                case 1:
                    userType = "HR";
                    validType = true;
                    break;

                case 2:
                    userType = "MGMT";
                    validType = true;
                    break;

                case 3:
                    userType = "EMP";
                    validType = true;
                    break;

                default:
                    cout << "-----------------------------------" << endl;
                    cout << "Invalid Entry...please press 1/2/3" << endl;
                    cout << "-----------------------------------" << endl;
                    validType = false;
            }

        }
        return userType;
    }