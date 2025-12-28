#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <set>
#include <stack>
#include <algorithm>
#include <iomanip>
#include <string>
#include <sstream>
#include <cctype>

using namespace std;

// ---------------- USER STRUCT ----------------
struct User {
    int id;
    string firstName, lastName;
    int age;
    char gender; // M/F
    vector<string> educationLevels; // Bachelor/Master/Other
    vector<string> degrees;
    vector<string> languagesKnown;
    string job;
    string religion;
    string city;
    string maritalStatus;
    string heightRange;
    string weightRange;
    string personality; // Introvert/Extrovert/Ambivert
    vector<string> interests;
    string email;
    string contact;
    int income; // Mandatory for male, optional for female
    string favSong;
    string favMovie;
    string note; // Description
    int profileStrength; // Calculated based on filled fields
};

// ---------------- GLOBAL DS ----------------
vector<User> users;                              // Linear DS
queue<pair<int,int>> receivedRequests;           // FIFO queue
unordered_map<int, unordered_map<int,string>> sentStatus; // HashMap for sent requests
unordered_map<int,set<int>> confirmedMatches;   // Non-linear set
unordered_map<int, vector<string>> userMessages; // Messages per user
stack<User> deletedProfiles;                     // Undo stack

// ---------------- HELPER FUNCTIONS ----------------
void calculateProfileStrength(User &u) {
    int score = 0;
    if(!u.firstName.empty()) score+=5;
    if(!u.lastName.empty()) score+=5;
    if(u.age>=18) score+=5;
    if(!u.educationLevels.empty()) score+=10;
    if(!u.job.empty()) score+=5;
    if(!u.religion.empty()) score+=5;
    if(!u.city.empty()) score+=5;
    if(!u.maritalStatus.empty()) score+=5;
    if(!u.heightRange.empty()) score+=2;
    if(!u.weightRange.empty()) score+=2;
    if(!u.personality.empty()) score+=5;
    if(!u.interests.empty()) score+=10;
    if(!u.email.empty()) score+=5;
    if(!u.contact.empty()) score+=5;
    if(u.gender=='M' && u.income>0) score+=5;
    if(!u.favSong.empty()) score+=2;
    if(!u.favMovie.empty()) score+=2;
    if(!u.note.empty()) score+=5;

    u.profileStrength = score;
}

void showProfile(const User &u, bool showContact=false, bool showAll=false) {
    cout << left << setw(5) << u.id 
         << setw(15) << u.firstName 
         << setw(15) << u.lastName 
         << setw(5) << u.age 
         << setw(8) << (u.gender=='M'?"Male":"Female")
         << setw(15) << u.job 
         << setw(10) << u.religion 
         << setw(12) << u.city 
         << setw(8) << u.maritalStatus
         << setw(5) << u.profileStrength << endl;

    if(showAll) {
        cout << "Education Levels: "; for(auto &e:u.educationLevels) cout<<e<<" "; cout<<"\n";
        cout << "Degrees: "; for(auto &d:u.degrees) cout<<d<<" "; cout<<"\n";
        cout << "Languages Known: "; for(auto &l:u.languagesKnown) cout<<l<<" "; cout<<"\n";
        cout << "Height: "<<u.heightRange<<"\nWeight: "<<u.weightRange<<"\nPersonality: "<<u.personality<<"\n";
        cout << "Interests: "; for(auto &i:u.interests) cout<<i<<" "; cout<<"\n";
        cout << "Email: "<<u.email<<"\n";
        if(showContact) cout<<"Contact: "<<u.contact<<"\n";
        if(u.gender=='M' || u.income>0) cout<<"Income: "<<u.income<<"\n";
        if(!u.favSong.empty()) cout<<"Favorite Song: "<<u.favSong<<"\n";
        if(!u.favMovie.empty()) cout<<"Favorite Movie: "<<u.favMovie<<"\n";
        if(!u.note.empty()) cout<<"Note: "<<u.note<<"\n";
    }
}

// ---------- CREATE PROFILE ----------------
void createProfile() {
    User u;
    u.id = users.size();
    cin.ignore();

    cout << "First Name: "; getline(cin,u.firstName);
    cout << "Last Name: "; getline(cin,u.lastName);

//-----AGE----------
    do {
        cout << "Age (>=18): "; cin >> u.age;
        if(u.age<18) cout<<"Minimum age is 18!\n";
    } while(u.age<18);

//------------GENDER
    do {
        cout << "Gender (M/F): "; cin >> u.gender; u.gender = toupper(u.gender);
        if(u.gender!='M' && u.gender!='F') cout<<"Enter M or F only!\n";
    } while(u.gender!='M' && u.gender!='F');

    cin.ignore();

//------- EDUCATION LEVEL ----------
int eduChoice;
cout << "\nSelect Education Level:\n";
cout << "1. Intermediate\n";
cout << "2. Bachelors\n";
cout << "3. Masters\n";
cout << "4. Other (manual entry)\n";
cout << "Choice: ";
cin >> eduChoice;
cin.ignore();

if (eduChoice == 1) {
    u.educationLevels.push_back("Intermediate");
}
else if (eduChoice == 2) {
    u.educationLevels.push_back("Bachelors");

    cout << "Enter degree(s) (comma separated): ";
    string degLine;
    getline(cin, degLine);

    string degree;
    stringstream ds(degLine);
    while (getline(ds, degree, ',')) {
        if (!degree.empty())
            u.degrees.push_back(degree);
    }
}
else if (eduChoice == 3) {
    u.educationLevels.push_back("Masters");

    cout << "Enter degree(s) (comma separated): ";
    string degLine;
    getline(cin, degLine);

    string degree;
    stringstream ds(degLine);
    while (getline(ds, degree, ',')) {
        if (!degree.empty())
            u.degrees.push_back(degree);
    }
}
else if (eduChoice == 4) {
    string customEdu;
    cout << "Enter your education level: ";
    getline(cin, customEdu);
    if (!customEdu.empty())
        u.educationLevels.push_back(customEdu);
}
else {
    cout << "Invalid choice. Education skipped.\n";
}


 /*  cout << "Education Level (Bachelor/Master/Other). Enter comma separated if multiple: ";
    string eduLine; getline(cin,eduLine); stringstream ss(eduLine); string temp;
    while(getline(ss,temp,',')){ if(!temp.empty()) u.educationLevels.push_back(temp); }

    for(auto &ed:u.educationLevels){
        if(ed=="Bachelor" || ed=="Master"){
            cout<<"Enter degrees for "<<ed<<": ";
            string degLine; getline(cin,degLine); stringstream ds(degLine);
            string d;
            while(getline(ds,d,',')){ if(!d.empty()) u.degrees.push_back(d);}
        }
    }

    cout<<"Languages Known (comma separated or manual entry): ";
    string langLine; getline(cin,langLine); stringstream ls(langLine);
    while(getline(ls,temp,',')){ if(!temp.empty()) u.languagesKnown.push_back(temp); }
*/

//------LANGUAGE KNOWN--------
cout << "\nLanguages Known (comma separated or manual entry): ";
string langLine;
getline(cin, langLine);

stringstream ls(langLine);
string lang;   

while (getline(ls, lang, ',')) {
    if (!lang.empty())
        u.languagesKnown.push_back(lang);
}
//-----------JOB-----------
    cout<<"Job: "; getline(cin,u.job);

//--------RELIGION-------
    cout<<"Religion: 1.Muslim 2.Christian 3.Buddhist 4.Atheist 5.Hindu 6.Other\nSelect: ";
    int rel; cin>>rel; cin.ignore();
    switch(rel){
        case 1: u.religion="Muslim"; break;
        case 2: u.religion="Christian"; break;
        case 3: u.religion="Buddhist"; break;
        case 4: u.religion="Atheist"; break;
        case 5: u.religion="Hindu"; break;
        default:
            cout<<"Enter religion manually: "; getline(cin,u.religion);
    }

    cout << "Select your city:\n";
cout << "1. Lahore\n2. Karachi\n3. Islamabad\n4. Faisalabad\n5. Multan\n6. Quetta\n7. Gujranwala\n";
cout << "8. Sahiwal\n9. Bahawalpur\n10. Rawalpindi\n11. Peshawar\n12. Abbottabad\n";
cout << "13. Other (manual entry)\n";
cout << "Enter choice (1-13): ";

int cityChoice;
cin >> cityChoice;
cin.ignore();

if(cityChoice >=1 && cityChoice <=12){
    switch(cityChoice){
        case 1: u.city="Lahore"; break;
        case 2: u.city="Karachi"; break;
        case 3: u.city="Islamabad"; break;
        case 4: u.city="Faisalabad"; break;
        case 5: u.city="Multan"; break;
        case 6: u.city="Quetta"; break;
        case 7: u.city="Gujranwala"; break;
        case 8: u.city="Sahiwal"; break;
        case 9: u.city="Bahawalpur"; break;
        case 10: u.city="Rawalpindi"; break;
        case 11: u.city="Peshawar"; break;
        case 12: u.city="Abbottabad"; break;
    }
} else if(cityChoice == 13){
    cout << "Enter city manually: ";
    getline(cin, u.city);
} else {
    cout << "Invalid choice. City left empty.\n";
    u.city = "";
}

    /*cout<<"City (select or enter manually, press enter to skip): ";
    getline(cin,u.city);*/
    cout<<"Marital Status: 1.Bachelor 2.Widowed 3.Divorced\nSelect: ";
    int ms; cin>>ms; cin.ignore();
    u.maritalStatus = (ms==1?"Bachelor":ms==2?"Widowed":"Divorced");

    cout<<"Select Height Range: 1.150-160 2.161-170 3.171-180 4.181-190 5.191-200\nChoice: ";
    int h; cin>>h; cin.ignore();
    switch(h){ case 1:u.heightRange="150-160"; break; case 2:u.heightRange="161-170"; break;
        case 3:u.heightRange="171-180"; break; case 4:u.heightRange="181-190"; break; default:u.heightRange="191-200"; }

    cout<<"Select Weight Range: 1.40-50 2.51-60 3.61-70 4.71-80 5.81-100\nChoice: ";
    int w; cin>>w; cin.ignore();
    switch(w){ case 1:u.weightRange="40-50"; break; case 2:u.weightRange="51-60"; break;
        case 3:u.weightRange="61-70"; break; case 4:u.weightRange="71-80"; break; default:u.weightRange="81-100"; }

    cout<<"Personality: 1.Introvert 2.Extrovert 3.Ambivert\nSelect: ";
    int p; cin>>p; cin.ignore();
    u.personality = (p==1?"Introvert":p==2?"Extrovert":"Ambivert");

    cout << "Interests/Hobbies (comma separated): ";
string interestLine;
getline(cin, interestLine);

stringstream is(interestLine);
string interest;   

while (getline(is, interest, ',')) {
    if (!interest.empty())
        u.interests.push_back(interest);
}

    /*cout<<"Interests/Hobbies (comma separated): "; string interestLine; getline(cin,interestLine);
    stringstream is(interestLine);
    while(getline(is,temp,',')){ if(!temp.empty()) u.interests.push_back(temp); }
*/
//-----------eMAIL AND CONTACT INFO--------
    cout<<"Email: "; getline(cin,u.email);
    cout<<"Contact No: "; getline(cin,u.contact);
//-------INCOME------
    if(u.gender=='M'){
        cout<<"Income (mandatory): "; cin>>u.income; cin.ignore();
    } else{
        cout<<"Income (optional, leave 0 if none): "; cin>>u.income; cin.ignore();
    }
//---------OTER INFO------
    cout<<"Favorite Song (optional): "; getline(cin,u.favSong);
    cout<<"Favorite Movie (optional): "; getline(cin,u.favMovie);
    cout<<"Add a note/description (optional): "; getline(cin,u.note);

    calculateProfileStrength(u);
    users.push_back(u);

    cout<<"\nProfile Created! Your User ID is: "<<u.id<<endl;
    showProfile(u,false,true);
}

//---------- VIEW ALL USERS ----------------
void displayAllUsers() {
    cout<<left<<setw(5)<<"ID"<<setw(15)<<"FirstName"<<setw(15)<<"LastName"<<setw(5)<<"Age"<<setw(8)<<"Gender"
        <<setw(15)<<"Job"<<setw(10)<<"Religion"<<setw(12)<<"City"<<setw(8)<<"Marital"<<setw(5)<<"Score"<<endl;
    for(auto &u:users) showProfile(u,false,false);
}

//------------- VIEW FILTERED USERS -----------
void viewFilteredUsers(int uid){
    if(uid<0 || uid>=users.size()){cout<<"Invalid ID!\n"; return;}
    User current = users[uid];
    cin.ignore();
    int minAge=18,maxAge=100;
    string filterPersonality="",filterJob="",filterEducation="",filterCity="",filterReligion="";
    char fchoice;
    cout<<"Apply filters? (y/n): "; cin>>fchoice; cin.ignore();
    if(tolower(fchoice)=='y'){
        string input;
        cout<<"Min Age (enter to skip): "; getline(cin,input); if(!input.empty()) minAge=stoi(input);
        cout<<"Max Age (enter to skip): "; getline(cin,input); if(!input.empty()) maxAge=stoi(input);
        cout<<"Personality (Introvert/Extrovert/Ambivert, enter to skip): "; getline(cin,filterPersonality);
        cout<<"Job (enter to skip): "; getline(cin,filterJob);
        cout<<"Education Level (enter to skip): "; getline(cin,filterEducation);
        cout<<"City (enter to skip): "; getline(cin,filterCity);
        cout<<"Religion (enter to skip): "; getline(cin,filterReligion);
    }

    vector<pair<User,int>> matchedUsers; // pair<user, score>
    int count=0;
    for(auto &u:users){
        if(u.id==uid) continue;
        if(current.gender=='M' && u.gender!='F') continue;
        if(current.gender=='F' && u.gender!='M') continue;
        if(u.age<minAge || u.age>maxAge) continue;
        if(!filterPersonality.empty() && u.personality!=filterPersonality) continue;
        if(!filterJob.empty() && u.job!=filterJob) continue;
        if(!filterEducation.empty() && find(u.educationLevels.begin(),u.educationLevels.end(),filterEducation)==u.educationLevels.end()) continue;
        if(!filterCity.empty() && u.city!=filterCity) continue;
        if(!filterReligion.empty() && u.religion!=filterReligion) continue;

        // Calculate match score
        int score = 0;
        if(abs(u.age - current.age)<=8) score+=20;
        int commonInterests=0;
        for(auto &i1:current.interests)
            for(auto &i2:u.interests) if(i1==i2) commonInterests++;
        score += min(commonInterests*10,50); // max 50
        matchedUsers.push_back({u,score});
        count++;
    }

    cout<<"\n"<<count<<" users matched your filters.\n";
    cout<<left<<setw(5)<<"ID"<<setw(15)<<"Name"<<setw(8)<<"Score"<<endl;
    for(auto &p:matchedUsers)
        cout<<setw(5)<<p.first.id<<setw(15)<<p.first.firstName<<" "<<p.first.lastName<<setw(8)<<p.second<<endl;

    // Send match request submenu
    for(auto &p:matchedUsers){
        cout<<"\nProfile: "; showProfile(p.first,false,false);
        cout<<"Send Match Request? 1.Yes 2.No: "; int ch; cin>>ch;
        if(ch==1){
            sentStatus[uid][p.first.id]="Pending";
            receivedRequests.push({uid,p.first.id});
            cout<<"Request sent!\n";
        }
    }
}

//--------------- TOP 3 SUGGESTED MATCHES ----------------
void showTopMatches(int uid){
    if(uid<0 || uid>=users.size()){cout<<"Invalid ID!\n"; return;}
    User current = users[uid];
    vector<pair<User,int>> scores;

    for(auto &u:users){
        if(u.id==uid) continue;
        if(current.gender=='M' && u.gender!='F') continue;
        if(current.gender=='F' && u.gender!='M') continue;

        int score = 0;
        if(abs(u.age - current.age)<=8) score+=20;
        int commonInterests=0;
        for(auto &i1:current.interests)
            for(auto &i2:u.interests) if(i1==i2) commonInterests++;
        score += min(commonInterests*10,50);
        scores.push_back({u,score});
    }

    sort(scores.begin(),scores.end(),[](pair<User,int> a,pair<User,int> b){return a.second>b.second;});
    cout<<"\n--- Top 3 Suggested Matches ---\n";
    for(int i=0;i<min(3,(int)scores.size());i++){
        cout<<"Profile "<<i+1<<": "<<scores[i].first.firstName<<" "<<scores[i].first.lastName
            <<", Score: "<<scores[i].second<<endl;
        cout<<"1.Match 2.Decline: "; int ch; cin>>ch;
        if(ch==1){
            sentStatus[uid][scores[i].first.id]="Pending";
            receivedRequests.push({uid,scores[i].first.id});
            cout<<"Request sent!\n";
        }
    }
}

// ---------------- VIEW RECEIVED REQUESTS ----------------
void viewReceivedRequests(int uid){
    if(uid<0 || uid>=users.size()){cout<<"Invalid ID!\n"; return;}
    int size=receivedRequests.size();
    while(size--){
        auto req = receivedRequests.front(); receivedRequests.pop();
        int sender=req.first,receiver=req.second;
        if(receiver!=uid){receivedRequests.push(req); continue;}
        cout<<"Request from: "; showProfile(users[sender],false,false);
        cout<<"1.Accept 2.Decline: "; int ch; cin>>ch;
        if(ch==1){
            sentStatus[sender][receiver]="Accepted";
            confirmedMatches[sender].insert(receiver);
            confirmedMatches[receiver].insert(sender);
            cout<<"Matched! Contact info revealed.\n";
            showProfile(users[sender],true,true);
        } else{
            sentStatus[sender][receiver]="Declined";
            cout<<"Request declined.\n";
        }
    }
}

// ---------------- VIEW SENT REQUEST STATUS ----------------
void viewSentStatus(int uid){
    if(uid<0 || uid>=users.size()){cout<<"Invalid ID!\n"; return;}
    for(auto &p:sentStatus[uid]){
        cout<<"To: "<<users[p.first].firstName<<" ID:"<<p.first<<" ? "<<p.second<<endl;
        cout<<"View all details? 1.Yes 2.No: "; int ch; cin>>ch;
        if(ch==1) showProfile(users[p.first],p.second=="Accepted",true);
    }
}

// ---------------- VIEW MATCHES AND MESSAGES ----------------
void viewMatches(int uid){
    if(uid<0 || uid>=users.size()){cout<<"Invalid ID!\n"; return;}
    for(auto mid:confirmedMatches[uid]){
        showProfile(users[mid],true,true);
        cout<<"Send Message? 1.Yes 2.No: "; int ch; cin>>ch;
        if(ch==1){
            cin.ignore();
            string msg; cout<<"Enter message: "; getline(cin,msg);
            userMessages[mid].push_back("From "+users[uid].firstName+": "+msg);
        }
    }
}

// ---------------- DELETE PROFILE ----------------
void deleteProfile(int uid){
    if(uid<0 || uid>=users.size()){cout<<"Invalid ID!\n"; return;}
    deletedProfiles.push(users[uid]);
    users.erase(users.begin()+uid);
    cout<<"Profile deleted. Undo stack updated.\n";
}

// ---------------- DASHBOARD MENU ----------------
void userDashboard(int uid){
    int choice;
    do{
        cout<<"\n--- Dashboard ---\n1. View Received Requests\n2. View Sent Request Status\n3. View Matches & Messages\n4. Back\nChoice: ";
        cin>>choice;
        switch(choice){
            case 1: viewReceivedRequests(uid); break;
            case 2: viewSentStatus(uid); break;
            case 3: viewMatches(uid); break;
            case 4: break;
            default: cout<<"Invalid choice\n";
        }
    }while(choice!=4);
}

int main() {
    int choice;
    do {
        cout << "\n=== MATCH DISCOVERY SYSTEM ===\n";
        cout << "1. Create Profile\n";
        cout << "2. Select Potential Match\n";
        cout << "3. View Dashboard\n";
        cout << "4. Delete Profile\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                createProfile();
                break;
            case 2: {
                int uid;
                cout << "Enter your User ID: "; cin >> uid;
                int subChoice;
                do {
                    cout << "\n--- Select Potential Match ---\n";
                    cout << "1. View All Profiles & Send Request\n";
                    cout << "2. Apply Filters & View Profiles\n";
                    cout << "3. View Top 3 Suggested Matches\n";
                    cout << "4. Back to Main Menu\n";
                    cout << "Enter choice: "; cin >> subChoice;

                    switch(subChoice) {
                        case 1: displayAllUsers(); break;
                        case 2: viewFilteredUsers(uid); break;
                        case 3: showTopMatches(uid); break;
                        case 4: break;
                        default: cout << "Invalid choice. Try again.\n";
                    }
                } while(subChoice != 4);
                break;
            }
            case 3: {
                int uid;
                cout << "Enter your User ID: "; cin >> uid;
                userDashboard(uid);
                break;
            }
            case 4: {
                int uid;
                cout << "Enter your User ID to delete: "; cin >> uid;
                deleteProfile(uid);
                break;
            }
            case 5:
                cout << "Exiting system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while(choice != 5);

    return 0;
}

