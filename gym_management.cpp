#include <iostream>
#include <vector> //Include vector library
#include <fstream> // Include file stream
using namespace std;

//Class for creating a person that member and trainer can inherit from
class Person {
  public:
    string getName() const { return name; }
    void setName(string n) { name = n; }
  protected:
    string name;
};

//Class for creating a trainer
class Trainer : public Person {
  public:
    string getSpecialization() const { return specialization; }
    void setSpecialization(string s) { specialization = s; }
    int getExperienceYears() const { return experienceYears; }
    void setExperienceYears(int ey) { experienceYears = ey; }
  
  private:
    string specialization;
    int experienceYears;
};

//Class for creating a class session
class ClassSession {
  public:
    string getClassName() const { return className; }
    void setClassName(string cn) { className = cn; }
    string getDescription() const { return description; }
    void setDescription(string d) { description = d; }
    int getDuration() const { return duration; }
    void setDuration(int d) { duration = d; }
    Trainer getInstructor() const { return instructor; }
    void setInstructor(Trainer i) { instructor = i; }
    int getMaxCapacity() const { return maxCapacity; }
    void setMaxCapacity(int mc) { maxCapacity = mc; }
    int getCurrentAttendance() const { return currentAttendance; }
    void setCurrentAttendance(int ca) { currentAttendance = ca; }
  
  private:
    string className;
    string description;
    int duration;
    Trainer instructor;
    int maxCapacity;
    int currentAttendance;
};

//Class for creating a member
class Member : public Person {
  public:    
    int getMemberID () const { return memberID; }
  
    string getMembershipStatus() const { return membershipStatus; }
    
    //depending on the number of loyalty points changes membership status
    void setMembershipStatus() {
      if(loyaltyPoints <= 2){
        membershipStatus = "New Member";
      }
      else if((loyaltyPoints >= 3) && (loyaltyPoints < 6)){
        membershipStatus = "Member";
      }
      else{
        membershipStatus = "Veteran";
      }
      
    }
    int getLoyaltyPoints() const { return loyaltyPoints; }
    void setLoyaltyPoints(int lp) { loyaltyPoints = lp;}
    void addLoyaltyPoints() { loyaltyPoints += 1; }
    static int getNextMemberID() {
      return nextMemberID++;
    }
    void setMemberID() {
      memberID = getNextMemberID();
    }
  
  private:
    int memberID;
    string membershipStatus;
    int loyaltyPoints;
    static int nextMemberID;
};

//nextMemberID made as 0 outside function
int Member::nextMemberID = 1;

//Class for creating attendance record
class Attendance {
public:
  ClassSession getSession() const { return session; }
  void setSession(ClassSession s) { session = s; }
  Member getMember() const { return member; }
  void setMember(Member m) { member = m; }

private:
  ClassSession session;
  Member member;
};

//Function to print menu
void PrintMenu() {
  cout << "......................................................................." << endl;
  cout << ".   o   \\ o /  _ o        __|    \\ /     |__         o _  \\ o /   o   ." << endl;
  cout << ".  /|\\    |     /\\   __\\o   \\o    |    o/     o/__   /\\     |    /|\\  ." << endl;
  cout << ".  / \\   / \\   | \\  /) |    ( \\  /o\\  / )    |   (\\  / |   / \\   / \\  ." << endl;
  cout << ".       .......................................................       ." << endl;
  cout << ". \\ o / .                                                     . \\ o / ." << endl;
  cout << ".   |   .                                                     .   |   ." << endl;
  cout << ".  / \\  .                                                     .  / \\  ." << endl;
  cout << ".       .                                                     .       ." << endl;
  cout << ".  _ o  .                       MENU :                        .  _ o  ." << endl;
  cout << ".   /\\  .                                                     .   /\\  ." << endl;
  cout << ".  | \\  .              1. Create a new member                .  | \\  ." << endl;
  cout << ".       .                                                     .       ." << endl;
  cout << ".       .              2. Create a new trainer                .       ." << endl;
  cout << ".  __\\o .                                                     .  __\\o ." << endl;
  cout << ". /) |  .              3. Create a class session              . /) |  ." << endl;
  cout << ".       .                                                     .       ." << endl;
  cout << ". __|   .              4. Check members                       . __|   ." << endl;
  cout << ".   \\o  .                                                     .    \\o ." << endl;
  cout << ".   ( \\ .              5. Check trainers                      .   ( \\ ." << endl;
  cout << ".       .                                                     .       ." << endl;
  cout << ".  \\ /  .              6. Attend class session                .  \\ /  ." << endl;
  cout << ".   |   .                                                     .   |   ." << endl;
  cout << ".  /o\\  .              7. Check attendance                    .  /o\\  ." << endl;
  cout << ".       .                                                     .       ." << endl;
  cout << ".   |__ .              8. Quit Session                        .   |__ ." << endl;
  cout << ". o/    .                                                     . o/    ." << endl;
  cout << "./ )    .                                                     ./ )    ." << endl;
  cout << ".       .                                                     .       ." << endl;
  cout << ".       .......................................................       ." << endl;
  cout << ".   o   \\ o /  _ o        __|    \\ /     |__         o _  \\ o /   o   ." << endl;
  cout << ".  /|\\    |     /\\   __\\o   \\o    |    o/     o/__   /\\     |    /|\\  ." << endl;
  cout << ".  / \\   / \\   | \\  /) |    ( \\  /o\\  / )    |   (\\  / |   / \\   / \\  ." << endl;
  cout << "......................................................................." << endl << endl;
  cout << "Enter your choice: ";
  }


// Function to save data to a file
void SaveToFile(const vector<Trainer>& trainers, const vector<ClassSession>& sessions, const vector<Member>& members, const vector<Attendance>& attendances) {
  string filename;
  cout << "Enter the filename to save: ";
  cin >> filename;
  ofstream outFile(filename);

  // Save trainers
  for (size_t i = 0; i < trainers.size(); ++i) {
    outFile << "Trainer" << endl;
    outFile << trainers[i].getName() << endl;
    outFile << trainers[i].getSpecialization() << endl;
    outFile << trainers[i].getExperienceYears() << endl;
  }

  // Save class sessions
  for (size_t i = 0; i < sessions.size(); ++i) {
    outFile << "Session" << endl;
    outFile << sessions[i].getClassName() << endl;
    outFile << sessions[i].getDescription() << endl;
    outFile << sessions[i].getDuration() << endl;
    outFile << sessions[i].getInstructor().getName() << endl;
    outFile << sessions[i].getMaxCapacity() << endl;
    outFile << sessions[i].getCurrentAttendance() << endl;
  }

  // Save members
  for (size_t i = 0; i < members.size(); ++i) {
    outFile << "Member" << endl;
    outFile << members[i].getName() << endl;
    outFile << members[i].getMemberID() << endl;
    outFile << members[i].getMembershipStatus() << endl;
    outFile << members[i].getLoyaltyPoints() << endl;
  }

  // Save attendance
  for (size_t i = 0; i < attendances.size(); ++i) {
    outFile << "Attendance" << endl;
    outFile << attendances[i].getSession().getClassName() << endl;
    outFile << attendances[i].getMember().getMemberID() << endl;
  }

  outFile.close();
}

// Function to load data from a file
void LoadFromFile(vector<Trainer>& trainers, vector<ClassSession>& sessions, vector<Member>& members, vector<Attendance>& attendances) {
  string filename;
  cout << "Enter the filename to load: ";
  cin >> filename;
  ifstream inFile(filename);
    
  if (!inFile.is_open()) {
    cout << "File does not exist." << endl << endl;
    return;
  }

  else {
    string line;
    while (getline(inFile, line)) {
      if (line == "Trainer") {
        Trainer trainer;
        getline(inFile, line);
        trainer.setName(line);
        getline(inFile, line);
        trainer.setSpecialization(line);
        getline(inFile, line);
        trainer.setExperienceYears(stoi(line));
        trainers.push_back(trainer);
      } 
          
      else if (line == "Session") {
        ClassSession session;
        getline(inFile, line);
        session.setClassName(line);
        getline(inFile, line);
        session.setDescription(line);
        getline(inFile, line);
        session.setDuration(stoi(line));
        getline(inFile, line);
        Trainer instructor;
        instructor.setName(line);
        session.setInstructor(instructor);
        getline(inFile, line);
        session.setMaxCapacity(stoi(line));
        getline(inFile, line);
        session.setCurrentAttendance(stoi(line));
        sessions.push_back(session);
      } 
          
      else if (line == "Member") {
        Member member;
        getline(inFile, line);
        member.setName(line);
        getline(inFile, line);
        member.setMemberID();
        getline(inFile, line);
        member.setMembershipStatus();
        getline(inFile, line);
        member.setLoyaltyPoints(stoi(line));
        members.push_back(member);
      } 
          
        else if (line == "Attendance") {
            Attendance attendance;
            getline(inFile, line);
            string sessionName = line;
            getline(inFile, line);
            int memberID = stoi(line);
            for (size_t j = 0; j < sessions.size(); ++j) {
                if (sessions[j].getClassName() == sessionName) {
                    attendance.setSession(sessions[j]);
                    break;
                }
            }
            for (size_t j = 0; j < members.size(); ++j) {
                if (members[j].getMemberID() == memberID) {
                    attendance.setMember(members[j]);
                    break;
                }
            }
            attendances.push_back(attendance);
        }
    }
    cout << "Data loaded successfully." << endl;
    inFile.close();
    }
  }

int main() {
  //create vectors for each class
  vector<Trainer> Trainers;
  vector<ClassSession> ClassSessions;
  vector<Member> Members;
  vector<Attendance> Attendances;
  string load;
  
  cout << "Do you want to load data from a file? (Y/N): ";
  cin >> load;
  if (load == "Y" || load == "y") {
      LoadFromFile(Trainers, ClassSessions, Members, Attendances);
  }
  
  string option;
  cout << endl;
  PrintMenu();
  cin >> option;
    
  while (option != "8") {
    if (option == "1") {
      // Implement creating a new member
      Member newMember;
      string newMemberName;
      cout << endl << "Enter Member Name: ";
      cin.ignore(); // Ignore any previous characters
      getline(cin, newMemberName);
      newMember.setName(newMemberName);
      newMember.setMemberID();
      newMember.setLoyaltyPoints(0);
      newMember.setMembershipStatus();

      // Add the new member to the vector
      Members.push_back(newMember);
      cout << endl <<"Member created successfully." << endl;
      cout << "Your Member ID is " << newMember.getMemberID() << endl;
      cout << "Your amount of loyalty points is at " << newMember.getLoyaltyPoints() << endl;
      cout << "You membership status is " << newMember.getMembershipStatus() << endl << endl;
      cout << "  - You can increase your loyalty points by attending class sessions." << endl << endl;
      cout << "  - You can change your membership status by reaching a certain amount of loyalty points." << endl << endl;
    }

    else if (option == "2") {
      // Implement creating a new trainer
      Trainer newTrainer;
      string newTrainerName;
      cout << endl << "Enter Trainer Name: ";
      cin.ignore(); // Ignore any previous characters
      getline(cin, newTrainerName);
      newTrainer.setName(newTrainerName);

      cout << "Enter Trainer Specialization: ";
      getline(cin, newTrainerName);
      newTrainer.setSpecialization(newTrainerName);

      int experienceYears;
      bool validInput = false;
      
      cout << "Enter Trainer Experience Years: ";
      while (!validInput) {
        try {
            // Attempt to read the input as an integer
            cin >> experienceYears;
            if (cin.fail()) {
              // If cin failed, throw an exception
              throw runtime_error("Invalid input. Please enter a valid number: ");
            }
            // If cin didn't fail, set validInput to true
            validInput = true;
          } 
        catch (const runtime_error& e) {
            // If an exception is caught, print the error message and clear the input stream
            cout << e.what() << endl;
            cin.clear();
            cin.ignore();
          }
      }
      
      
      newTrainer.setExperienceYears(experienceYears);

      // Add the new trainer to the vector
      Trainers.push_back(newTrainer);
      cout << endl;
      cout << "Trainer created successfully." << endl;
      cout << "Specialization is " << newTrainer.getSpecialization() << endl;
      cout << newTrainer.getName() << " has " << newTrainer.getExperienceYears() << " years of experience" << endl;
      cout << endl;
    }

    else if (option == "3") {
      //Must have at least one member to create a class session
      if (Members.empty()) {
          cout << endl <<"You must register a member first." << endl << endl;
      }

      //Must have at least one trainer to create a class session
      else if (Trainers.empty()){
        cout << endl << "You must register a trainer first." << endl << endl;
      }
        
      else {
        // Implement creating a new class session
        ClassSession newSession;
        cout << endl << "Enter Class Name: ";
        cin.ignore(); // Ignore any previous characters
        string className;
        getline(cin, className);
        newSession.setClassName(className);
  
        cout << "Enter Description: ";
        string description;
        getline(cin, description);
        newSession.setDescription(description);
  
        cout << "Enter Duration in minutes: ";
        int duration;
        bool validInput = false;
        
        while (!validInput) {
          try {
              // Attempt to read the input as an integer
            cin >> duration;
            if (cin.fail()) {
              // If cin failed, throw an exception
              throw runtime_error("Invalid input. Please enter a valid number: ");
            }
              // If cin didn't fail, set validInput to true
            validInput = true;
          } 
          
          catch (const runtime_error& e) {
            // If an exception is caught, print the error message and clear the input stream
            cout << e.what() << endl;
            cin.clear();
            cin.ignore();
          }
        }
        
      //Set the duration if it is between 0 and 500
      if((duration > 0) && (duration <= 500)) {
        newSession.setDuration(duration);
      }  
        
      else {
        cout << "The duration must be between 0 and 500 minutes." << endl;
        cout << "Enter Duration in minutes: ";
        cin >> duration;
      }
      
      //Shows avaliable trainers
      cout << "Available Trainers:" << endl;
      for (size_t i = 0; i < Trainers.size(); ++i) {
        cout << i + 1 << ". " << Trainers[i].getName() << endl;
      }
        
      int trainerIndex;
      cout << "Select Trainer for this session: ";

        bool validInput2 = false;

        while (!validInput2) {
          try {
              // Attempt to read the input as an integer
              cin >> trainerIndex;
              if (cin.fail()) {
                // If cin failed, throw an exception
                throw runtime_error("Invalid input. Please enter a valid number: ");
              }
              // If cin didn't fail, set validInput to true
              validInput2 = true;
            } 
          catch (const runtime_error& e) {
              // If an exception is caught, print the error message and clear the input stream
              cout << e.what() << endl;
              cin.clear();
              cin.ignore();
            }
        }
              
      if (trainerIndex > 0 && trainerIndex <= Trainers.size()) {
        newSession.setInstructor(Trainers[trainerIndex - 1]);
      } 
        
      else {
        cout << "Invalid trainer selection." << endl;
      }

      cout << "Enter Max Capacity: ";
      int maxCapacity;
      bool validInput3 = false;
      while (!validInput3) {
        try {
            // Attempt to read the input as an integer
          cin >> maxCapacity;
          if (cin.fail()) {
            // If cin failed, throw an exception
            throw runtime_error("Invalid input. Please enter a valid number: ");
          }
          // If cin didn't fail, set validInput to true
          validInput3 = true;
        } 
        
        catch (const runtime_error& e) {
          // If an exception is caught, print the error message and clear the input stream
          cout << e.what() << endl;
          cin.clear();
          cin.ignore();
      }
    }
      
      newSession.setMaxCapacity(maxCapacity);

      // Set initial attendance to 0
      newSession.setCurrentAttendance(0);

      // Add the new session to the vector
      ClassSessions.push_back(newSession);
      cout << "Class created successfully." << endl;
      cout << endl;
      }
    }

    else if (option == "4") {
        // Implement checking members
        if (Members.empty()) {
            cout << endl << "No members registered yet." << endl;
        } 
        else {
          cout << endl << "Members:" << endl << endl;
          for (size_t i = 0; i < Members.size(); ++i) {
              const Member& member = Members[i];
              cout << "Name: " << member.getName() << endl << "  ID: ";
              cout << member.getMemberID() << endl;
              cout << "  Loyalty Points: " << member.getLoyaltyPoints() << endl;
              cout << "  Membership Status: " << member.getMembershipStatus() << endl << endl;
          }
        }
    }

    else if (option == "5") {
        // Implement checking trainers
      if (Trainers.empty()) {
            cout << endl << "No trainers registered yet." << endl;
        } 
      else{
        cout << endl << "Trainers:" << endl << endl;
        for (size_t i = 0; i < Trainers.size(); ++i) {
            const Trainer& trainer = Trainers[i];
            cout << "Name: " << trainer.getName() << endl;
            cout << "  Specialization: " << trainer.getSpecialization() << endl;
            cout << "  Years of Experience: " << trainer.getExperienceYears() << endl << endl;
        }
      }
    }

      else if (option == "6") {
          // Implement attending class session
          if (ClassSessions.empty()) {
              cout << endl << "No class sessions available." << endl;
          } else {
              cout << "Available Sessions:" << endl;
              for (size_t i = 0; i < ClassSessions.size(); ++i) {
                  cout << i + 1 << ". " << ClassSessions[i].getClassName() << endl;
              }
              int sessionIndex;
              cout << "Select Session to Attend: ";
              cin >> sessionIndex;
              if (sessionIndex > 0 && sessionIndex <= ClassSessions.size()) {
                  ClassSession& session = ClassSessions[sessionIndex - 1];
                  if (session.getCurrentAttendance() < session.getMaxCapacity()) {
                      cout << "Enter Member ID: ";
                      int memberID;
                      bool validInput = false;

                      while (!validInput) {
                          try {
                              // Attempt to read the input as an integer
                              cin >> memberID;
                              if (cin.fail()) {
                                  // If cin failed, throw an exception
                                  throw runtime_error("Invalid input. Please enter a valid number: ");
                              }
                              // If cin didn't fail, set validInput to true
                              validInput = true;
                          } catch (const runtime_error& e) {
                              // If an exception is caught, print the error message and clear the input stream
                              cout << e.what() << endl;
                              cin.clear();
                              cin.ignore();
                          }
                      }

                      // Check if the member has already attended this session
                      bool alreadyAttended = false;
                      for (size_t i = 0; i < Attendances.size(); ++i) {
                          if (Attendances[i].getSession().getClassName() == session.getClassName() &&
                              Attendances[i].getMember().getMemberID() == memberID) {
                              alreadyAttended = true;
                              break;
                          }
                      }

                      if (alreadyAttended) {
                          cout << "Member has already attended this session." << endl;
                      } else {
                          // Find member by ID
                          bool found = false;
                          for (size_t i = 0; i < Members.size(); ++i) {
                              if (Members[i].getMemberID() == memberID) {
                                  found = true;
                                  // Create attendance record
                                  Attendance newAttendance;
                                  newAttendance.setSession(session);
                                  newAttendance.setMember(Members[i]);
                                  Members[i].addLoyaltyPoints();
                                  Members[i].setMembershipStatus();
                                  // Add attendance record
                                  Attendances.push_back(newAttendance);
                                  // Update session attendance
                                  session.setCurrentAttendance(session.getCurrentAttendance() + 1); 
                                  cout << Members[i].getName() << " has attended " << session.getClassName() << "." << endl;
                                  cout << "Attendance recorded successfully." << endl << endl;
                                  break;
                              }
                          }
                          if (!found) {
                              cout << "Member not found." << endl << endl;
                          }
                      }
                  } else {
                      cout << "Session is full. Cannot attend." << endl << endl;
                  }
              } else {
                  cout << "Invalid session selection." << endl << endl;
              }
          }
      }


    else if (option == "7") {
        // Implement checking attendance
        if(Attendances.empty()) {
          cout << endl << "No attendance records available." << endl;
        }
        else {
        cout << "Available Sessions:" << endl;
        for (size_t i = 0; i < ClassSessions.size(); ++i) {
            cout << i + 1 << ". " << ClassSessions[i].getClassName() << endl;
        }
        cout << endl;
        int sessionIndex;
        bool validInput = false;
        cout << "Select Session to Check Attendance: ";\
          while (!validInput) {
            try {
                // Attempt to read the input as an integer
                cin >> sessionIndex;
                if (cin.fail()) {
                  // If cin failed, throw an exception
                  throw runtime_error("Invalid input. Please enter a valid number: ");
                }
                // If cin didn't fail, set validInput to true
                validInput = true;
              } 
            catch (const runtime_error& e) {
                // If an exception is caught, print the error message and clear the input stream
                cout << e.what() << endl;
                cin.clear();
                cin.ignore();
              }
          }
        //if sessionIndex is within the parameters then check the attendance record
        if (sessionIndex > 0 && sessionIndex <= ClassSessions.size()) {
            ClassSession& session = ClassSessions[sessionIndex - 1];
            cout << "Attendance for Session " << session.getClassName() << ":" << endl;
            for (size_t i = 0; i < Attendances.size(); ++i) {
              if (Attendances[i].getSession().getClassName() == session.getClassName()) {
                cout << "Member: " << Attendances[i].getMember().getName() << " - Attended." << endl;
              }
            }
        }
        else {
          cout << "Invalid session selection." << endl << endl;
        }
      }
    }
    else {
      cout << "Invalid session selection." << endl << endl;
    }
    // Prompt for the next option
    cout << endl;
    string menu = "a"; 
    while(menu != "x"){
      cout << "Enter x to access menu: ";
      cin >> menu;
    }

    cout << endl;
    PrintMenu();
    cin >> option;
  }

  string save;
  cout << "Do you want to save data to a file? (Y/N): ";
  cin >> save;
  if (save == "Y" || save == "y") {
      SaveToFile(Trainers, ClassSessions, Members, Attendances);
      cout << "Data saved successfully." << endl;
  }
  
  cout << "Exiting the program. Goodbye!" << endl;
  return 0;
}
