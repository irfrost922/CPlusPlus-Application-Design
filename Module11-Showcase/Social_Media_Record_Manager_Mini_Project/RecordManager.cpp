#include "RecordManager.h"
#include "Validation.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <unordered_map>

using namespace std;

RecordManager::RecordManager(int maximumRecords) {
    capacity = maximumRecords;
    recordCount = 0;
    records = new DatasetRecord[capacity];
}

RecordManager::~RecordManager() {
    delete[] records;
}

int RecordManager::binarySearch(const string& participantId) const {
    int left = 0;
    int right = recordCount - 1;

    while (left <= right) {
        int middle = left + (right - left) / 2;
        string middleId = records[middle].getParticipantId();

        if (middleId == participantId) {
            return middle;
        }

        if (middleId < participantId) {
            left = middle + 1;
        } else {
            right = middle - 1;
        }
    }

    return -1;
}

bool RecordManager::addRecord(const DatasetRecord& newRecord) {
    if (recordCount >= capacity ||
        !isValidParticipantId(newRecord.getParticipantId()) ||
        trim(newRecord.getPrimaryPlatform()).empty() ||
        newRecord.getPrimaryPlatform().find('|') != string::npos ||
        !isValidDailyHours(newRecord.getDailyHours())) {
        return false;
    }

    if (binarySearch(newRecord.getParticipantId()) != -1) {
        return false;
    }

    int insertIndex = recordCount;

    while (insertIndex > 0 &&
           records[insertIndex - 1].getParticipantId() >
               newRecord.getParticipantId()) {
        records[insertIndex] = records[insertIndex - 1];
        insertIndex--;
    }

    records[insertIndex] = newRecord;
    recordCount++;
    return true;
}

bool RecordManager::deleteRecord(const string& participantId) {
    int recordIndex = binarySearch(participantId);

    if (recordIndex == -1) {
        return false;
    }

    for (int i = recordIndex; i < recordCount - 1; i++) {
        records[i] = records[i + 1];
    }

    recordCount--;
    return true;
}

void RecordManager::displayRecords() const {
    cout << "\n=== SOCIAL MEDIA DATASET RECORDS ===" << endl;
    cout << left << setw(16) << "Participant ID"
         << setw(16) << "Daily Hours"
         << "Primary Platform" << endl;
    cout << string(52, '-') << endl;

    for (int i = 0; i < recordCount; i++) {
        records[i].display();
    }
}

double RecordManager::calculateAverageHours() const {
    if (recordCount == 0) {
        return 0.0;
    }

    double totalHours = 0.0;

    for (int i = 0; i < recordCount; i++) {
        totalHours += records[i].getDailyHours();
    }

    return totalHours / recordCount;
}

void RecordManager::displayFastSummary() const {
    cout << "\n=== FAST DATASET SUMMARY ===" << endl;

    if (recordCount == 0) {
        cout << "No records are available to summarize." << endl;
        return;
    }

    double totalHours = 0.0;
    int highestUsageIndex = 0;
    unordered_map<string, int> platformCounts;

    // This single pass performs the main calculations in O(n) time.
    for (int i = 0; i < recordCount; i++) {
        totalHours += records[i].getDailyHours();
        platformCounts[records[i].getPrimaryPlatform()]++;

        if (records[i].getDailyHours() >
            records[highestUsageIndex].getDailyHours()) {
            highestUsageIndex = i;
        }
    }

    string mostCommonPlatform;
    int mostCommonCount = 0;

    for (const auto& platform : platformCounts) {
        if (platform.second > mostCommonCount ||
            (platform.second == mostCommonCount &&
             (mostCommonPlatform.empty() ||
              platform.first < mostCommonPlatform))) {
            mostCommonPlatform = platform.first;
            mostCommonCount = platform.second;
        }
    }

    cout << "Records processed: " << recordCount << endl;
    cout << "Average daily usage: " << fixed << setprecision(2)
         << totalHours / recordCount << " hours" << endl;
    cout << "Highest usage: "
         << records[highestUsageIndex].getParticipantId() << " ("
         << records[highestUsageIndex].getDailyHours() << " hours)" << endl;
    cout << "Most common platform: " << mostCommonPlatform << " ("
         << mostCommonCount << " record(s))" << endl;
    cout << "Performance: one array scan, O(n) time." << endl;
}

bool RecordManager::loadFromFile(const string& fileName) {
    ifstream inputFile(fileName);

    if (!inputFile.is_open()) {
        return false;
    }

    recordCount = 0;
    string line;

    while (getline(inputFile, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream row(line);
        string id;
        string hoursText;
        string platform;

        getline(row, id, '|');
        getline(row, hoursText, '|');
        getline(row, platform);

        try {
            size_t processedCharacters = 0;
            double hours = stod(hoursText, &processedCharacters);

            if (processedCharacters != hoursText.length() ||
                !addRecord(DatasetRecord(trim(id),
                                         trim(platform),
                                         hours))) {
                cout << "Skipped invalid file row: " << line << endl;
            }
        } catch (...) {
            cout << "Skipped invalid file row: " << line << endl;
        }
    }

    return true;
}

bool RecordManager::saveToFile(const string& fileName) const {
    ofstream outputFile(fileName);

    if (!outputFile.is_open()) {
        return false;
    }

    for (int i = 0; i < recordCount; i++) {
        outputFile << records[i].getParticipantId() << "|"
                   << fixed << setprecision(1)
                   << records[i].getDailyHours() << "|"
                   << records[i].getPrimaryPlatform() << endl;
    }

    return true;
}

DatasetRecord* RecordManager::getRecordPointer(int index) {
    if (index < 0 || index >= recordCount) {
        return nullptr;
    }

    return &records[index];
}

int RecordManager::getRecordCount() const {
    return recordCount;
}
