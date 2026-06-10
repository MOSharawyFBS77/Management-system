#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstdlib>

using namespace std;

// --- Enums for Status Tracking ---
enum MessageStatus { NOT_SENT, SENT, FAILED };
enum InteractionStatus { NO_REPLY, REPLIED, INTERESTED, NOT_INTERESTED };

// --- Customer Structure ---
struct Customer {
    int id;
    string name;
    string phoneNumber;
    MessageStatus msgStatus;
    InteractionStatus interactStatus;
    string lastReplyText;
};

// --- System Variables ---
vector<Customer> customerDatabase;
string globalMessageText = "Hello! Thank you for choosing our service. Let us know if you have any questions.";
int nextCustomerId = 1;

// --- Helper Functions for String Conversion ---
string getMsgStatusStr(MessageStatus status) {
    switch (status) {
        case NOT_SENT: return "Not Sent";
        case SENT:     return "Sent";
        case FAILED:   return "Failed";
    }
    return "Unknown";
}

string getInteractStatusStr(InteractionStatus status) {
    switch (status) {
        case NO_REPLY:       return "No Reply";
        case REPLIED:        return "Replied";
        case INTERESTED:     return "Interested";
        case NOT_INTERESTED: return "Not Interested";
    }
    return "Unknown";
}

// --- CORE FUNCTIONALITIES ---

// 1. Initial Seeding of Database with Sample Data
void seedDatabase() {
    customerDatabase.push_back({nextCustomerId++, "John Doe", "+1234567890", NOT_SENT, NO_REPLY, ""});
    customerDatabase.push_back({nextCustomerId++, "Alice Smith", "+1987654321", NOT_SENT, NO_REPLY, ""});
    customerDatabase.push_back({nextCustomerId++, "Ahmed Ali", "+9665000000", NOT_SENT, NO_REPLY, ""});
    customerDatabase.push_back({nextCustomerId++, "Karim Hassan", "+2010000000", NOT_SENT, NO_REPLY, ""});
    customerDatabase.push_back({nextCustomerId++, "Elena Petrova", "+790000000", NOT_SENT, NO_REPLY, ""});
}

// 2. Add New Customer (Real-time update)
void addCustomer() {
    cout << "\n=========================================\n";
    cout << "          ADD NEW CONTACT                \n";
    cout << "=========================================\n";
    string name, phone;
    cin.ignore();
    cout << "Enter Customer Name: ";
    getline(cin, name);
    cout << "Enter Phone Number: ";
    getline(cin, phone);

    Customer newCust = {nextCustomerId++, name, phone, NOT_SENT, NO_REPLY, ""};
    customerDatabase.push_back(newCust);
    cout << "\n>> Success: Contact Added Successfully (ID: " << newCust.id << ")\n";
}

// 3. Update Broadcast Template Text
void updateMessageText() {
    cout << "\n=========================================\n";
    cout << "       UPDATE BROADCAST TEXT             \n";
    cout << "=========================================\n";
    cout << "Current Message Template:\n\"" << globalMessageText << "\"\n\n";
    cin.ignore();
    cout << "Enter New Unified Message Text: ";
    getline(cin, globalMessageText);
    cout << "\n>> Success: Unified Message Template Updated.\n";
}

// 4. Send Message Broadcast (Simulates up to 10k items daily limit)
void triggerBroadcast() {
    cout << "\n=========================================\n";
    cout << "       EXECUTING MASS BROADCAST          \n";
    cout << "=========================================\n";
    
    if (customerDatabase.empty()) {
        cout << ">> Error: Database is empty. No messages sent.\n";
        return;
    }

    srand(time(0));
    int sentCount = 0;
    int failedCount = 0;
    
    cout << "Processing network requests...\n";
    for (auto &cust : customerDatabase) {
        // High limits tracking safely within the standard dynamic array
        if (cust.msgStatus == NOT_SENT || cust.msgStatus == FAILED) {
            // Simulating real network delivery check (90% success rate, 10% failure)
            int randomOutcome = rand() % 100;
            if (randomOutcome > 10) { 
                cust.msgStatus = SENT;
                sentCount++;
            } else {
                cust.msgStatus = FAILED;
                failedCount++;
            }
        }
    }
    cout << ">> Broadcast Process Completed.\n";
    cout << ">> Successfully Dispatched: " << sentCount << " messages.\n";
    cout << ">> Failed Transmissions: " << failedCount << " messages.\n";
}

// 5. Simulate Inbound Replies / Customer Interaction
void simulateReplies() {
    cout << "\n=========================================\n";
    cout << "       SIMULATING LIVE CUSTOMER REPLIES   \n";
    cout << "=========================================\n";
    
    srand(time(0));
    int replyCount = 0;
    string sampleReplies[] = {"Yes, I am interested!", "No thanks.", "Please send more details.", "Can you call me?", "Stop messaging me."};

    for (auto &cust : customerDatabase) {
        if (cust.msgStatus == SENT && cust.interactStatus == NO_REPLY) {
            // 50% chance the customer replies
            if (rand() % 2 == 0) {
                int index = rand() % 5;
                cust.lastReplyText = sampleReplies[index];
                cust.interactStatus = REPLIED;
                
                // Categorize interaction based on keywords
                if (index == 0 || index == 2 || index == 3) {
                    cust.interactStatus = INTERESTED;
                } else {
                    cust.interactStatus = NOT_INTERESTED;
                }
                replyCount++;
            }
        }
    }
    cout << ">> Simulation Complete. " << replyCount << " new customer responses captured.\n";
}

// 6. View & Manage Database (All Contacts & Interaction Panel)
void viewContactsDashboard() {
    cout << "\n=========================================================================================\n";
    cout << "                                  CUSTOMER DATABASE MANAGEMENT                           \n";
    cout << "=========================================================================================\n";
    cout << left << setw(5) << "ID" << setw(20) << "Name" << setw(15) << "Phone" << setw(15) << "Msg Status" << setw(18) << "Interaction" << "Last Response\n";
    cout << "-----------------------------------------------------------------------------------------\n";
    
    for (const auto &cust : customerDatabase) {
        cout << left << setw(5) << cust.id 
             << setw(20) << cust.name 
             << setw(15) << cust.phoneNumber 
             << setw(15) << getMsgStatusStr(cust.msgStatus) 
             << setw(18) << getInteractStatusStr(cust.interactStatus) 
             << cust.lastReplyText << "\n";
    }
    cout << "=========================================================================================\n";
}

// 7. Search and Dynamic Filtering
void searchAndFilterDashboard() {
    cout << "\n=========================================\n";
    cout << "         SEARCH & FILTER CENTRE          \n";
    cout << "=========================================\n";
    cout << "1. Search by Phone Number\n";
    cout << "2. Filter by Interaction Category\n";
    cout << "Choose option: ";
    int choice;
    cin >> choice;

    if (choice == 1) {
        string searchPhone;
        cout << "Enter phone number to lookup: ";
        cin >> searchPhone;
        cout << "\nResult:\n";
        bool found = false;
        for (const auto& cust : customerDatabase) {
            if (cust.phoneNumber == searchPhone) {
                cout << "ID: " << cust.id << " | Name: " << cust.name << " | Msg: " << getMsgStatusStr(cust.msgStatus) << " | Status: " << getInteractStatusStr(cust.interactStatus) << "\n";
                found = true;
                break;
            }
        }
        if(!found) cout << "No contact found with number: " << searchPhone << "\n";
    } 
    else if (choice == 2) {
        cout << "Choose category (0: No Reply, 1: Replied, 2: Interested, 3: Not Interested): ";
        int cat;
        cin >> cat;
        InteractionStatus filterType = static_cast<InteractionStatus>(cat);
        
        cout << "\nFiltered Contacts:\n";
        for (const auto& cust : customerDatabase) {
            if (cust.interactStatus == filterType) {
                cout << "ID: " << cust.id << " | Name: " << cust.name << " | Phone: " << cust.phoneNumber << " | Response: " << cust.lastReplyText << "\n";
            }
        }
    }
}

// 8. Generate Reports & Live Statistics Export Engine
void generateReports() {
    int total = customerDatabase.size();
    int totalSent = 0, totalFailed = 0, totalNotSent = 0;
    int interacted = 0, notInteracted = 0, interested = 0, notInterested = 0;

    for (const auto &cust : customerDatabase) {
        if (cust.msgStatus == SENT) totalSent++;
        else if (cust.msgStatus == FAILED) totalFailed++;
        else totalNotSent++;

        if (cust.interactStatus == NO_REPLY) notInteracted++;
        else {
            interacted++;
            if (cust.interactStatus == INTERESTED) interested++;
            if (cust.interactStatus == NOT_INTERESTED) notInterested++;
        }
    }

    // Console output screen
    cout << "\n=========================================\n";
    cout << "       SYSTEM ANALYTICS & REPORTS        \n";
    cout << "=========================================\n";
    cout << "Total Database Capacity    : " << total << " contacts\n";
    cout << "Messages Dispatched Today  : " << totalSent << "\n";
    cout << "Failed Deliveries          : " << totalFailed << "\n";
    cout << "Pending Messages Queue     : " << totalNotSent << "\n";
    cout << "-----------------------------------------\n";
    cout << "Total Active Responders    : " << interacted << "\n";
    cout << "Dormant / No Reply Users   : " << notInteracted << "\n";
    cout << "   --> Lead Category - Hot (Interested)  : " << interested << "\n";
    cout << "   --> Lead Category - Cold (Not Int.)   : " << notInterested << "\n";
    cout << "=========================================\n";

    // Export Engine to external CSV/TXT Report document
    ofstream reportFile("System_Performance_Report.txt");
    if (reportFile.is_open()) {
        reportFile << "=========================================\n";
        reportFile << "       AUTOMATED EXPORTED PERFORMANCE REPORT\n";
        reportFile << "=========================================\n";
        reportFile << "Total Records Evaluated : " << total << "\n";
        reportFile << "Delivered Messages      : " << totalSent << "\n";
        reportFile << "Failed Outages          : " << totalFailed << "\n";
        reportFile << "Interacted Base         : " << interacted << "\n";
        reportFile << "Dormant Base            : " << notInteracted << "\n";
        reportFile.close();
        cout << ">> Success: File 'System_Performance_Report.txt' written and exported.\n";
    } else {
        cout << ">> Error updating storage media files.\n";
    }
}

// --- MAIN CONTROLLER MENU ---
int main() {
    seedDatabase(); // Inject mock records instantly
    int mainInputSelection = 0;

    while (true) {
        cout << "\n==================================================\n";
        cout << "   MASS BROADCAST SYSTEM & CRM DASHBOARD (C++)   \n";
        cout << "==================================================\n";
        cout << "1. View Admin Dashboard & Contacts Tracking\n";
        cout << "2. Broadcast Unified Template Message (Daily Max 10k)\n";
        cout << "3. Simulate & Parse Customer Inbound Replies\n";
        cout << "4. Inject/Register New Contact Number\n";
        cout << "5. Change Unified Text Message Content\n";
        cout << "6. Query Search & Advanced Targeting Filters\n";
        cout << "7. Compile Analytics and Export Performance File\n";
        cout << "8. Terminate System Sessions\n";
        cout << "--------------------------------------------------\n";
        cout << "Select Operation Mode (1-8): ";
        cin >> mainInputSelection;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid Option. Please reboot or enter integers only.\n";
            continue;
        }

        switch (mainInputSelection) {
            case 1: viewContactsDashboard(); break;
            case 2: triggerBroadcast(); break;
            case 3: simulateReplies(); break;
            case 4: addCustomer(); break;
            case 5: updateMessageText(); break;
            case 6: searchAndFilterDashboard(); break;
            case 7: generateReports(); break;
            case 8: 
                cout << "\nTerminating security runtime execution loops. Goodbye.\n";
                return 0;
            default: 
                cout << "Target instruction outside application boundary ranges. Choose 1-8.\n";
        }
    }
    return 0;
}