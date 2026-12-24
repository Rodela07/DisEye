#ifndef FATIHA_H
#define FATIHA_H

/* =========================================================================
   FATIHA MODULE: DENGUE MANAGEMENT SYSTEM (SDRM v4.0 — CLINICAL MINT THEME)
   Role Mapping: 1 = Admin | 2 = Citizen / Patient | 3 = Volunteer
   Public Entry Points:
     - dengueMenu(int role);
     - dengueMenuUser(struct User *currentUser);
   ========================================================================= */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "common.h"

/* ---------------- ISOLATED DENGUE HELPERS ---------------- */
static void dngClearBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

static int dngReadInt(void)
{
    int val;
    if (scanf("%d", &val) != 1) {
        dngClearBuffer();
        return -1;
    }
    dngClearBuffer();
    return val;
}

static long dngReadLong(void)
{
    long val;
    if (scanf("%ld", &val) != 1) {
        dngClearBuffer();
        return -1;
    }
    dngClearBuffer();
    return val;
}

static void dngReadCleanLine(char *buf, int size)
{
    if (fgets(buf, size, stdin) != NULL) {
        if (strchr(buf, '\n') == NULL) {
            dngClearBuffer();
        }
        buf[strcspn(buf, "\r\n")] = '\0';
        for (int i = 0; buf[i] != '\0'; i++) {
            if (buf[i] == '|') buf[i] = '/';
        }
    } else {
        buf[0] = '\0';
    }
}

static int dngStrCaseCmp(const char *a, const char *b)
{
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

static void dngAuditLog(const char *actor, const char *action, const char *details)
{
    char actorBuf[40];
    char msg[160];
    snprintf(actorBuf, sizeof(actorBuf), "%s", (actor && actor[0]) ? actor : "System");
    snprintf(msg, sizeof(msg), "[DENGUE] %s - %s", action, details);
    for (int i = 0; actorBuf[i] != '\0'; i++) {
        if (actorBuf[i] == ',') actorBuf[i] = ' ';
    }
    for (int i = 0; msg[i] != '\0'; i++) {
        if (msg[i] == ',') msg[i] = ' ';
    }
    logAuditEvent(actorBuf, msg);
}

/* ---------------- DATA STRUCTURES & SEEDED DEFAULTS ---------------- */
#define DNG_MAX_WATER_REPORTS   150
#define DNG_MAX_AREA_REPORTS    150
#define DNG_MAX_BLOOD_DONORS    150
#define DNG_MAX_TASKS           150
#define DNG_MAX_HOSPITALS        80
#define DNG_MAX_PLATELET_REQ    150
#define DNG_MAX_FOGGING_SCHED   100

struct DngWaterReport {
    int reportId;
    char location[100];
    char description[100];
    char reportedBy[30];
    char status[25];        /* Reported -> Sprayed -> Cleared */
    char verifiedBy[30];
};

struct DngAreaReport {
    int areaId;
    char areaName[100];
    int casesCount;
    char riskLevel[25];     /* Pending Review / High Risk / Moderate Risk / Low Risk / Cleaned / Safe */
    char details[150];
};

struct DngBloodDonor {
    char username[30];
    char fullName[50];
    char bloodGroup[10];
    char phone[20];
    char area[100];
    int isAvailable;        /* 1 = Available, 0 = Unavailable */
};

struct DngTask {
    int taskId;
    char areaName[100];
    char taskType[40];      /* Fogging Spray / Mosquito Cleaning / Larvicide Drive */
    char assignedVolunteer[30];
    char status[25];        /* Pending / In Progress / Completed */
    char completionNotes[120];
};

struct DngHospital {
    int hospitalId;
    char name[80];
    char area[50];
    int generalBedsAvailable;
    int icuBedsAvailable;
    char bedStatus[20];     /* Available / Limited / Full */
    char ns1TestInfo[60];
    char hotline[25];
};

struct DngPlateletSOS {
    int sosId;
    char patientName[50];
    char bloodGroup[10];
    int bagsNeeded;
    char hospitalName[80];
    char contactPhone[20];
    char urgency[20];       /* Critical / Urgent / Moderate */
    char matchedDonor[50];
    char status[20];        /* Pending -> Matched -> Fulfilled */
};

struct DngFoggingSchedule {
    int scheduleId;
    char wardOrArea[60];
    char sprayDate[25];
    char assignedTeam[50];
    char driveType[35];
    char status[20];        /* Scheduled / Completed */
};

static struct DngWaterReport dngWaterReports[DNG_MAX_WATER_REPORTS] = {
    {1, "Mirpur-10, Road 4 (Behind Primary School)", "Clogged drain & stagnant rainwater with larvae", "rafi_citizen", "Reported", "Unassigned"},
    {2, "Uttara Sector 7, Park Lane Alley", "Discarded tires & plastic buckets holding water", "citizen_09", "Sprayed", "volunteer_01"},
    {3, "Dhanmondi Road 27, Construction Basement", "Deep stagnant rainwater pool near residential block", "faisal_bd", "Reported", "Unassigned"},
    {4, "Mugda Medical College Back Gate Drain", "Blocked municipal drain requiring larvicide", "nadia_dhk", "Cleared", "sadia_vol"}
};
static int dngWaterCount = 4;

static struct DngAreaReport dngAreaReports[DNG_MAX_AREA_REPORTS] = {
    {1, "Mirpur-10 & Kazipara", 48, "High Risk", "Dense residential blocks, multiple construction sites"},
    {2, "Mugda & Bashabo", 36, "High Risk", "High patient admission rate near Mugda Medical"},
    {3, "Uttara Sector 7", 19, "Moderate Risk", "Ongoing fogging drive and drain cleanup"},
    {4, "Dhanmondi Lake Zone", 8, "Low Risk", "Regular larvicide spraying active"},
    {5, "Gulshan-2 Diplomatic Zone", 2, "Cleaned / Safe", "All stagnant water spots cleared & verified"}
};
static int dngAreaCount = 5;

static struct DngBloodDonor dngDonors[DNG_MAX_BLOOD_DONORS] = {
    {"tanvir_vol", "Tanvir Ahmed", "B+", "01711-223344", "Mirpur-10, Dhaka", 1},
    {"sadia_vol", "Sadia Islam", "O+", "01819-556677", "Dhanmondi, Dhaka", 1},
    {"kamrul_bd", "Kamrul Ahsan", "A+", "01614-404040", "Mugda, Dhaka", 1},
    {"nayeem_h", "Nayeem Hasan", "O-", "01711-101010", "Uttara Sector 7, Dhaka", 1},
    {"tanjila_r", "Tanjila Rahman", "AB+", "01515-505050", "Banani, Dhaka", 1},
    {"mahmud_99", "Mahmudul Hasan", "B-", "01812-202020", "Mohammadpur, Dhaka", 1}
};
static int dngDonorCount = 6;

static struct DngTask dngTasks[DNG_MAX_TASKS] = {
    {101, "Mirpur-10 & Kazipara", "Fogging Spray", "volunteer_01", "In Progress", "North block sprayed; south lane remaining"},
    {102, "Mugda & Bashabo", "Mosquito Cleaning", "sadia_vol", "Pending", "Assigned for drain larvicide treatment"},
    {103, "Dhanmondi Road 27", "Larvicide Drive", "volunteer_01", "Completed", "Basement water treated and owner notified"}
};
static int dngTaskCount = 3;

static struct DngHospital dngHospitals[DNG_MAX_HOSPITALS] = {
    {1, "Mugda Medical College & Hospital", "Mugda, Dhaka", 24, 4, "Limited", "NS1 + CBC 24/7 (Govt Free / BDT 100)", "02-7275021"},
    {2, "Dhaka Medical College Hospital (DMCH)", "Bakshibazar, Dhaka", 18, 2, "Limited", "Dedicated Dengue Ward + NS1/CBC 24/7", "02-55165088"},
    {3, "DNCC Dedicated Dengue Hospital", "Mohakhali, Dhaka", 65, 12, "Available", "24/7 Dengue Desk, NS1, CBC & Platelet Support", "01713-091936"},
    {4, "Kurmitola General Hospital", "Cantonment / Uttara", 32, 5, "Available", "NS1 Antigen & CBC Lab (08:00 AM - 10:00 PM)", "02-55062388"},
    {5, "Popular Diagnostic & Hospital", "Dhanmondi-2, Dhaka", 10, 3, "Limited", "24/7 NS1 + CBC + Apheresis Platelet Unit", "10636"}
};
static int dngHospitalCount = 5;

static struct DngPlateletSOS dngPlateletReqs[DNG_MAX_PLATELET_REQ] = {
    {501, "Tariqul Islam", "B+", 2, "Mugda Medical College & Hospital", "01712-998877", "Critical", "Unassigned", "Pending"},
    {502, "Farhana Akter", "O+", 1, "Dhaka Medical College Hospital (DMCH)", "01815-443322", "Urgent", "Sadia Islam (01819-556677)", "Matched"},
    {503, "Mehedi Hasan", "A+", 2, "DNCC Dedicated Dengue Hospital", "01911-665544", "Critical", "Unassigned", "Pending"}
};
static int dngPlateletCount = 3;

static struct DngFoggingSchedule dngFogging[DNG_MAX_FOGGING_SCHED] = {
    {301, "Mirpur-10 & Kazipara (Ward 3)", "2026-12-05 (08:30 AM)", "DNCC Squad Alpha", "Adulticide Fogging", "Scheduled"},
    {302, "Mugda & Bashabo (Ward 6)", "2026-12-06 (09:00 AM)", "DSCC Rapid Vector Team", "Larvicide & Fogging", "Scheduled"},
    {303, "Uttara Sector 7 (Ward 1)", "2026-12-07 (04:30 PM)", "DNCC North Unit", "Adulticide Fogging", "Scheduled"},
    {304, "Dhanmondi Lake & Road 27", "2026-12-03 (08:00 AM)", "DSCC Zone-1 Team", "Larvicide Spray", "Completed"}
};
static int dngFoggingCount = 4;

static char dngCentralWarning[200] = "ALERT: High Aedes mosquito breeding risk after recent rain in Mirpur & Mugda! Clear stagnant water every 3 days.";
static int dngDataLoaded = 0;

/* ---------------- FILE PERSISTENCE ---------------- */
static void dngSaveWaterReports(void)
{
    FILE *fp = fopen("dengue_water_reports.txt", "w");
    if (!fp) return;
    for (int i = 0; i < dngWaterCount; i++) {
        fprintf(fp, "%d|%s|%s|%s|%s|%s\n",
                dngWaterReports[i].reportId, dngWaterReports[i].location,
                dngWaterReports[i].description, dngWaterReports[i].reportedBy,
                dngWaterReports[i].status, dngWaterReports[i].verifiedBy);
    }
    fclose(fp);
}

static void dngSaveAreaReports(void)
{
    FILE *fp = fopen("dengue_area_reports.txt", "w");
    if (!fp) return;
    for (int i = 0; i < dngAreaCount; i++) {
        fprintf(fp, "%d|%s|%d|%s|%s\n",
                dngAreaReports[i].areaId, dngAreaReports[i].areaName,
                dngAreaReports[i].casesCount, dngAreaReports[i].riskLevel,
                dngAreaReports[i].details);
    }
    fclose(fp);
}

static void dngSaveDonors(void)
{
    FILE *fp = fopen("dengue_donors.txt", "w");
    if (!fp) return;
    for (int i = 0; i < dngDonorCount; i++) {
        fprintf(fp, "%s|%s|%s|%s|%s|%d\n",
                dngDonors[i].username, dngDonors[i].fullName,
                dngDonors[i].bloodGroup, dngDonors[i].phone,
                dngDonors[i].area, dngDonors[i].isAvailable);
    }
    fclose(fp);
}

static void dngSaveTasks(void)
{
    FILE *fp = fopen("dengue_tasks.txt", "w");
    if (!fp) return;
    for (int i = 0; i < dngTaskCount; i++) {
        fprintf(fp, "%d|%s|%s|%s|%s|%s\n",
                dngTasks[i].taskId, dngTasks[i].areaName, dngTasks[i].taskType,
                dngTasks[i].assignedVolunteer, dngTasks[i].status,
                dngTasks[i].completionNotes);
    }
    fclose(fp);
}

static void dngSaveHospitals(void)
{
    FILE *fp = fopen("dengue_hospitals.txt", "w");
    if (!fp) return;
    for (int i = 0; i < dngHospitalCount; i++) {
        fprintf(fp, "%d|%s|%s|%d|%d|%s|%s|%s\n",
                dngHospitals[i].hospitalId, dngHospitals[i].name, dngHospitals[i].area,
                dngHospitals[i].generalBedsAvailable, dngHospitals[i].icuBedsAvailable,
                dngHospitals[i].bedStatus, dngHospitals[i].ns1TestInfo, dngHospitals[i].hotline);
    }
    fclose(fp);
}

static void dngSavePlateletReqs(void)
{
    FILE *fp = fopen("dengue_platelet_sos.txt", "w");
    if (!fp) return;
    for (int i = 0; i < dngPlateletCount; i++) {
        fprintf(fp, "%d|%s|%s|%d|%s|%s|%s|%s|%s\n",
                dngPlateletReqs[i].sosId, dngPlateletReqs[i].patientName,
                dngPlateletReqs[i].bloodGroup, dngPlateletReqs[i].bagsNeeded,
                dngPlateletReqs[i].hospitalName, dngPlateletReqs[i].contactPhone,
                dngPlateletReqs[i].urgency, dngPlateletReqs[i].matchedDonor,
                dngPlateletReqs[i].status);
    }
    fclose(fp);
}

static void dngSaveFogging(void)
{
    FILE *fp = fopen("dengue_fogging_schedule.txt", "w");
    if (!fp) return;
    for (int i = 0; i < dngFoggingCount; i++) {
        fprintf(fp, "%d|%s|%s|%s|%s|%s\n",
                dngFogging[i].scheduleId, dngFogging[i].wardOrArea,
                dngFogging[i].sprayDate, dngFogging[i].assignedTeam,
                dngFogging[i].driveType, dngFogging[i].status);
    }
    fclose(fp);
}

static void dngSaveWarning(void)
{
    FILE *fp = fopen("dengue_warning.txt", "w");
    if (!fp) return;
    fprintf(fp, "%s\n", dngCentralWarning);
    fclose(fp);
}

static void dngInitData(void)
{
    if (dngDataLoaded) return;
    dngDataLoaded = 1;

    FILE *fp = fopen("dengue_water_reports.txt", "r");
    if (fp) {
        int idx = 0;
        while (idx < DNG_MAX_WATER_REPORTS &&
               fscanf(fp, "%d|%99[^|]|%99[^|]|%29[^|]|%24[^|]|%29[^\n]\n",
                      &dngWaterReports[idx].reportId, dngWaterReports[idx].location,
                      dngWaterReports[idx].description, dngWaterReports[idx].reportedBy,
                      dngWaterReports[idx].status, dngWaterReports[idx].verifiedBy) == 6) {
            idx++;
        }
        if (idx > 0) dngWaterCount = idx;
        fclose(fp);
    } else {
        dngSaveWaterReports();
    }

    fp = fopen("dengue_area_reports.txt", "r");
    if (fp) {
        int idx = 0;
        while (idx < DNG_MAX_AREA_REPORTS &&
               fscanf(fp, "%d|%99[^|]|%d|%24[^|]|%149[^\n]\n",
                      &dngAreaReports[idx].areaId, dngAreaReports[idx].areaName,
                      &dngAreaReports[idx].casesCount, dngAreaReports[idx].riskLevel,
                      dngAreaReports[idx].details) == 5) {
            idx++;
        }
        if (idx > 0) dngAreaCount = idx;
        fclose(fp);
    } else {
        dngSaveAreaReports();
    }

    fp = fopen("dengue_donors.txt", "r");
    if (fp) {
        int idx = 0;
        while (idx < DNG_MAX_BLOOD_DONORS &&
               fscanf(fp, "%29[^|]|%49[^|]|%9[^|]|%19[^|]|%99[^|]|%d\n",
                      dngDonors[idx].username, dngDonors[idx].fullName,
                      dngDonors[idx].bloodGroup, dngDonors[idx].phone,
                      dngDonors[idx].area, &dngDonors[idx].isAvailable) == 6) {
            idx++;
        }
        if (idx > 0) dngDonorCount = idx;
        fclose(fp);
    } else {
        dngSaveDonors();
    }

    fp = fopen("dengue_tasks.txt", "r");
    if (fp) {
        int idx = 0;
        while (idx < DNG_MAX_TASKS &&
               fscanf(fp, "%d|%99[^|]|%39[^|]|%29[^|]|%24[^|]|%119[^\n]\n",
                      &dngTasks[idx].taskId, dngTasks[idx].areaName, dngTasks[idx].taskType,
                      dngTasks[idx].assignedVolunteer, dngTasks[idx].status,
                      dngTasks[idx].completionNotes) == 6) {
            idx++;
        }
        if (idx > 0) dngTaskCount = idx;
        fclose(fp);
    } else {
        dngSaveTasks();
    }

    fp = fopen("dengue_hospitals.txt", "r");
    if (fp) {
        int idx = 0;
        while (idx < DNG_MAX_HOSPITALS &&
               fscanf(fp, "%d|%79[^|]|%49[^|]|%d|%d|%19[^|]|%59[^|]|%24[^\n]\n",
                      &dngHospitals[idx].hospitalId, dngHospitals[idx].name, dngHospitals[idx].area,
                      &dngHospitals[idx].generalBedsAvailable, &dngHospitals[idx].icuBedsAvailable,
                      dngHospitals[idx].bedStatus, dngHospitals[idx].ns1TestInfo,
                      dngHospitals[idx].hotline) == 8) {
            idx++;
        }
        if (idx > 0) dngHospitalCount = idx;
        fclose(fp);
    } else {
        dngSaveHospitals();
    }

    fp = fopen("dengue_platelet_sos.txt", "r");
    if (fp) {
        int idx = 0;
        while (idx < DNG_MAX_PLATELET_REQ &&
               fscanf(fp, "%d|%49[^|]|%9[^|]|%d|%79[^|]|%19[^|]|%19[^|]|%49[^|]|%19[^\n]\n",
                      &dngPlateletReqs[idx].sosId, dngPlateletReqs[idx].patientName,
                      dngPlateletReqs[idx].bloodGroup, &dngPlateletReqs[idx].bagsNeeded,
                      dngPlateletReqs[idx].hospitalName, dngPlateletReqs[idx].contactPhone,
                      dngPlateletReqs[idx].urgency, dngPlateletReqs[idx].matchedDonor,
                      dngPlateletReqs[idx].status) == 9) {
            idx++;
        }
        if (idx > 0) dngPlateletCount = idx;
        fclose(fp);
    } else {
        dngSavePlateletReqs();
    }

    fp = fopen("dengue_fogging_schedule.txt", "r");
    if (fp) {
        int idx = 0;
        while (idx < DNG_MAX_FOGGING_SCHED &&
               fscanf(fp, "%d|%59[^|]|%24[^|]|%49[^|]|%34[^|]|%19[^\n]\n",
                      &dngFogging[idx].scheduleId, dngFogging[idx].wardOrArea,
                      dngFogging[idx].sprayDate, dngFogging[idx].assignedTeam,
                      dngFogging[idx].driveType, dngFogging[idx].status) == 6) {
            idx++;
        }
        if (idx > 0) dngFoggingCount = idx;
        fclose(fp);
    } else {
        dngSaveFogging();
    }

    fp = fopen("dengue_warning.txt", "r");
    if (fp) {
        if (fgets(dngCentralWarning, sizeof(dngCentralWarning), fp) != NULL) {
            dngCentralWarning[strcspn(dngCentralWarning, "\r\n")] = '\0';
        }
        fclose(fp);
    } else {
        dngSaveWarning();
    }
}

/* ---------------- BLOOD DONOR DIRECTORY ---------------- */
static void dngRegisterAsDonor(void)
{
    clearScreen();
    printHeaderBox("BLOOD & PLATELET DONOR REGISTRATION", "Dengue Emergency Donor Directory");
    if (dngDonorCount >= DNG_MAX_BLOOD_DONORS) {
        printf(" %s[Error]: Donor directory capacity reached.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    printf(" Enter Your Username: ");
    dngReadCleanLine(dngDonors[dngDonorCount].username, sizeof(dngDonors[dngDonorCount].username));

    printf(" Enter Full Name: ");
    dngReadCleanLine(dngDonors[dngDonorCount].fullName, sizeof(dngDonors[dngDonorCount].fullName));

    printf(" Blood Group (A+, A-, B+, B-, AB+, AB-, O+, O-): ");
    dngReadCleanLine(dngDonors[dngDonorCount].bloodGroup, sizeof(dngDonors[dngDonorCount].bloodGroup));

    printf(" Contact Phone Number: ");
    dngReadCleanLine(dngDonors[dngDonorCount].phone, sizeof(dngDonors[dngDonorCount].phone));

    printf(" Location / Area (e.g. Mirpur-10, Uttara, Mugda): ");
    dngReadCleanLine(dngDonors[dngDonorCount].area, sizeof(dngDonors[dngDonorCount].area));

    dngDonors[dngDonorCount].isAvailable = 1;
    dngDonorCount++;
    dngSaveDonors();
    dngAuditLog(dngDonors[dngDonorCount - 1].username, "Register-Blood-Donor", dngDonors[dngDonorCount - 1].bloodGroup);

    printf("\n %s[Success]: Registered as an active blood/platelet donor!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    pauseScreen();
}

static void dngSearchBloodDonors(void)
{
    clearScreen();
    printHeaderBox("DENGUE BLOOD & PLATELET DONOR DIRECTORY", "Register or Find Matching Active Donors");
    printf(" %s[1]%s %sRegister / Become a Blood Donor%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
    printf(" %s[2]%s %sSearch Donors by Blood Group%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
    printf(" %s[3]%s %sView All Registered Donors%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
    printf("\n %s[0]%s %sBack%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
    printDivider(70);
    printf(" %sEnter option:%s ", CLR_BRIGHT_WHITE, CLR_RESET);

    int option = dngReadInt();
    if (option <= 0) return;

    if (option == 1) {
        dngRegisterAsDonor();
    } else if (option == 2) {
        char group[10];
        int found = 0;

        clearScreen();
        printHeaderBox("SEARCH DONORS BY BLOOD GROUP", "Active Blood / Platelet Donors");
        printf(" Enter Blood Group needed (e.g. A+, O+, B-): ");
        dngReadCleanLine(group, sizeof(group));

        printf("\n %sMatching Available Donors:%s\n", CLR_TH_ACCENT, CLR_RESET);
        printDivider(90);
        printf(" %s%-14s | %-18s | %-6s | %-14s | %-24s%s\n",
               CLR_BRIGHT_WHITE, "Username", "Full Name", "Blood", "Phone", "Location", CLR_RESET);
        printDivider(90);

        for (int i = 0; i < dngDonorCount; i++) {
            if (dngStrCaseCmp(dngDonors[i].bloodGroup, group) == 0 && dngDonors[i].isAvailable) {
                printf(" %-14s | %-18s | %s%-6s%s | %-14s | %-24s\n",
                       dngDonors[i].username, dngDonors[i].fullName,
                       CLR_BRIGHT_RED, dngDonors[i].bloodGroup, CLR_RESET,
                       dngDonors[i].phone, dngDonors[i].area);
                found = 1;
            }
        }
        if (!found) {
            printf(" %s[Info]: No active donors found for group '%s'.%s\n", CLR_DIM, group, CLR_RESET);
        }
        pauseScreen();
    } else if (option == 3) {
        clearScreen();
        printHeaderBox("ALL REGISTERED BLOOD DONORS", "Verified Community & Volunteer Directory");
        printf(" Total Registered Donors: %s%d%s\n", CLR_BRIGHT_GREEN, dngDonorCount, CLR_RESET);
        if (dngDonorCount == 0) {
            printf(" %sNo blood donors registered yet.%s\n", CLR_DIM, CLR_RESET);
        } else {
            printDivider(90);
            printf(" %s%-14s | %-18s | %-6s | %-14s | %-24s%s\n",
                   CLR_BRIGHT_WHITE, "Username", "Full Name", "Blood", "Phone", "Location", CLR_RESET);
            printDivider(90);
            for (int i = 0; i < dngDonorCount; i++) {
                printf(" %-14s | %-18s | %s%-6s%s | %-14s | %-24s\n",
                       dngDonors[i].username, dngDonors[i].fullName,
                       CLR_BRIGHT_RED, dngDonors[i].bloodGroup, CLR_RESET,
                       dngDonors[i].phone, dngDonors[i].area);
            }
        }
        pauseScreen();
    }
}

/* ---------------- CITIZEN FUNCTIONS (role == 2) ---------------- */
static void dngSmartSymptomChecker(void)
{
    int score = 0, ans;

    clearScreen();
    printHeaderBox("SMART DENGUE SYMPTOM CHECKER", "Self-Assessment Risk Screening");
    printf(" Answer with %s1 (Yes)%s or %s0 (No)%s:\n\n", CLR_BRIGHT_GREEN, CLR_RESET, CLR_BRIGHT_RED, CLR_RESET);

    printf(" 1. Sudden high fever (104 F / 40 C)? (1/0): ");
    ans = dngReadInt(); if (ans == 1) score += 2;

    printf(" 2. Severe headache or pain behind the eyes? (1/0): ");
    ans = dngReadInt(); if (ans == 1) score += 2;

    printf(" 3. Joint or muscle pain? (1/0): ");
    ans = dngReadInt(); if (ans == 1) score += 2;

    printf(" 4. Skin rashes, nausea, or vomiting? (1/0): ");
    ans = dngReadInt(); if (ans == 1) score += 1;

    printf(" 5. Signs of bleeding (nosebleed / gum bleeding)? (1/0): ");
    ans = dngReadInt(); if (ans == 1) score += 3;

    printf("\n");
    printDivider(70);
    if (score >= 6) {
        printf(" %sRISK: HIGH DENGUE RISK DETECTED!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        printf(" Advice: Consult a doctor immediately and take a Dengue NS1 / CBC blood test.\n");
    } else if (score >= 3) {
        printf(" %sRISK: MODERATE DENGUE SYMPTOMS DETECTED.%s\n", CLR_TH_ACCENT, CLR_RESET);
        printf(" Advice: Rest well, drink plenty of fluids (ORS/Coconut water), and monitor fever.\n");
    } else {
        printf(" %sRISK: LOW RISK.%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
        printf(" Advice: Keep monitoring temperature and stay hydrated.\n");
    }
    printDivider(70);
    pauseScreen();
}

static void dngShowSymptomInfo(void)
{
    clearScreen();
    printHeaderBox("BASIC DENGUE SYMPTOM INFORMATION", "Health Awareness & Emergency Warning Signs");
    printf(" %sCommon Symptoms:%s\n", CLR_TH_ACCENT, CLR_RESET);
    printf("  - High fever (up to 104F / 40C)\n");
    printf("  - Severe muscle and joint pains\n");
    printf("  - Pain behind the eyes\n");
    printf("  - Nausea, vomiting, and fatigue\n");
    printf("  - Skin red rashes (appearing 2-5 days after fever start)\n\n");
    printf(" %sEmergency Warning Signs (Seek Immediate ER):%s\n", CLR_BRIGHT_RED, CLR_RESET);
    printf("  - Severe abdominal pain\n");
    printf("  - Persistent vomiting & bleeding gums/nose\n");
    printf("  - Rapid drop in blood platelet counts\n");
    pauseScreen();
}

static void dngReportDirtyWater(void)
{
    clearScreen();
    printHeaderBox("REPORT DIRTY / STAGNANT WATER", "Aedes Breeding Spot Reporting");
    if (dngWaterCount >= DNG_MAX_WATER_REPORTS) {
        printf(" %s[Error]: Report queue full.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    dngWaterReports[dngWaterCount].reportId = dngWaterCount + 1;
    printf(" Enter Location Address: ");
    dngReadCleanLine(dngWaterReports[dngWaterCount].location, sizeof(dngWaterReports[dngWaterCount].location));

    printf(" Describe Stagnant Water Spot: ");
    dngReadCleanLine(dngWaterReports[dngWaterCount].description, sizeof(dngWaterReports[dngWaterCount].description));

    strcpy(dngWaterReports[dngWaterCount].reportedBy, "Citizen");
    strcpy(dngWaterReports[dngWaterCount].status, "Reported");
    strcpy(dngWaterReports[dngWaterCount].verifiedBy, "Unassigned");
    dngWaterCount++;
    dngSaveWaterReports();
    dngAuditLog("Citizen", "Report-Dirty-Water", dngWaterReports[dngWaterCount - 1].location);

    printf("\n %s[Success]: Report #%d saved for volunteer inspection & spraying!%s\n",
           CLR_BRIGHT_GREEN, dngWaterCount, CLR_RESET);
    pauseScreen();
}

static void dngReportAffectedArea(void)
{
    clearScreen();
    printHeaderBox("REPORT DENGUE-AFFECTED LOCATION", "Community Case Outbreak Reporting");
    if (dngAreaCount >= DNG_MAX_AREA_REPORTS) {
        printf(" %s[Error]: Area report queue full.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    dngAreaReports[dngAreaCount].areaId = dngAreaCount + 1;
    printf(" Enter Location / Address: ");
    dngReadCleanLine(dngAreaReports[dngAreaCount].areaName, sizeof(dngAreaReports[dngAreaCount].areaName));

    printf(" Estimated Dengue Cases in this Location: ");
    int cases = dngReadInt();
    dngAreaReports[dngAreaCount].casesCount = (cases > 0) ? cases : 1;

    printf(" Additional Details (e.g. Near school, open canal): ");
    dngReadCleanLine(dngAreaReports[dngAreaCount].details, sizeof(dngAreaReports[dngAreaCount].details));

    strcpy(dngAreaReports[dngAreaCount].riskLevel, "Pending Review");
    dngAreaCount++;
    dngSaveAreaReports();
    dngAuditLog("Citizen", "Report-Dengue-Area", dngAreaReports[dngAreaCount - 1].areaName);

    printf("\n %s[Success]: Dengue affected location reported & saved!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    pauseScreen();
}

static void dngViewAwarenessMessages(void)
{
    clearScreen();
    printHeaderBox("DENGUE AWARENESS MESSAGES", "Prevention Guidelines & Live Warning");
    printf(" %sCurrent Warning:%s %s%s%s\n\n", CLR_BRIGHT_RED, CLR_RESET, CLR_BRIGHT_WHITE, dngCentralWarning, CLR_RESET);
    printf(" %sPrevention Tips:%s\n", CLR_TH_PRIMARY, CLR_RESET);
    printf("  1. Clear stagnant water from plant pots, tyres, and buckets every 3 days.\n");
    printf("  2. Use mosquito nets while sleeping, even during daytime.\n");
    printf("  3. Wear long-sleeved clothes during dawn and dusk peak biting hours.\n");
    printf("  4. Apply insect repellent spray or lotion on exposed skin.\n");
    pauseScreen();
}

static void dngViewHotspotsAndFogging(void)
{
    clearScreen();
    printHeaderBox("LIVE DENGUE HOTSPOTS & FOGGING SCHEDULE", "Active Outbreak Zones & City Corporation Spray Drives");
    printf(" %sWARNING:%s %s%s%s\n", CLR_BRIGHT_RED, CLR_RESET, CLR_TH_ACCENT, dngCentralWarning, CLR_RESET);
    printDivider(96);

    printf(" %s--- AREA-WISE DENGUE RISK ZONES ---%s\n", CLR_TH_ACCENT, CLR_RESET);
    printf(" %s%-3s | %-26s | %-5s | %-15s | %-34s%s\n",
           CLR_BRIGHT_WHITE, "ID", "Area / Ward", "Cases", "Risk Level", "Field Notes", CLR_RESET);
    printDivider(96);
    for (int i = 0; i < dngAreaCount; i++) {
        const char *rClr = CLR_BRIGHT_GREEN;
        if (dngStrCaseCmp(dngAreaReports[i].riskLevel, "High Risk") == 0) rClr = CLR_BRIGHT_RED;
        else if (dngStrCaseCmp(dngAreaReports[i].riskLevel, "Moderate Risk") == 0) rClr = CLR_TH_ACCENT;

        printf(" %-3d | %-26s | %-5d | %s%-15s%s | %-34s\n",
               dngAreaReports[i].areaId, dngAreaReports[i].areaName,
               dngAreaReports[i].casesCount, rClr, dngAreaReports[i].riskLevel, CLR_RESET,
               dngAreaReports[i].details);
    }

    printf("\n %s--- UPCOMING CITY CORPORATION FOGGING & LARVICIDE SCHEDULE ---%s\n", CLR_TH_ACCENT, CLR_RESET);
    printf(" %s%-4s | %-28s | %-21s | %-22s | %-10s%s\n",
           CLR_BRIGHT_WHITE, "ID", "Ward / Area", "Date & Time", "Assigned Team", "Status", CLR_RESET);
    printDivider(96);
    for (int i = 0; i < dngFoggingCount; i++) {
        const char *sClr = (dngStrCaseCmp(dngFogging[i].status, "Completed") == 0)
                           ? CLR_BRIGHT_GREEN : CLR_TH_PRIMARY;
        printf(" %-4d | %-28s | %-21s | %-22s | %s%-10s%s\n",
               dngFogging[i].scheduleId, dngFogging[i].wardOrArea,
               dngFogging[i].sprayDate, dngFogging[i].assignedTeam,
               sClr, dngFogging[i].status, CLR_RESET);
    }
    printDivider(96);
    pauseScreen();
}

static void dngViewHospitalDirectory(void)
{
    clearScreen();
    printHeaderBox("DENGUE HOSPITAL, ICU BED & NS1 TEST DIRECTORY", "Live Bed Availability & 24/7 Testing Labs");
    printf(" %s%-3s | %-34s | %-18s | %-4s | %-3s | %-9s | %-12s%s\n",
           CLR_BRIGHT_WHITE, "ID", "Hospital Name", "Area", "Gen", "ICU", "Status", "Hotline", CLR_RESET);
    printDivider(96);
    for (int i = 0; i < dngHospitalCount; i++) {
        const char *bClr = CLR_BRIGHT_GREEN;
        if (dngStrCaseCmp(dngHospitals[i].bedStatus, "Full") == 0) bClr = CLR_BRIGHT_RED;
        else if (dngStrCaseCmp(dngHospitals[i].bedStatus, "Limited") == 0) bClr = CLR_TH_ACCENT;

        printf(" %-3d | %-34s | %-18s | %-4d | %-3d | %s%-9s%s | %-12s\n",
               dngHospitals[i].hospitalId, dngHospitals[i].name, dngHospitals[i].area,
               dngHospitals[i].generalBedsAvailable, dngHospitals[i].icuBedsAvailable,
               bClr, dngHospitals[i].bedStatus, CLR_RESET, dngHospitals[i].hotline);
        printf("     %s-> Lab/Test Info:%s %s\n", CLR_DIM, CLR_RESET, dngHospitals[i].ns1TestInfo);
    }
    printDivider(96);
    printf(" %sDGHS Dengue Helpline:%s 16263  |  %sNational Emergency:%s 999\n",
           CLR_TH_PRIMARY, CLR_RESET, CLR_TH_PRIMARY, CLR_RESET);
    pauseScreen();
}

static void dngPlateletSOSBoard(void)
{
    clearScreen();
    printHeaderBox("EMERGENCY BLOOD & PLATELET SOS BOARD", "Urgent Dengue Transfusion Requests & Live Matching");
    printf(" %s%-5s | %-16s | %-5s | %-4s | %-28s | %-9s | %-11s%s\n",
           CLR_BRIGHT_WHITE, "SOS#", "Patient Name", "Group", "Bags", "Hospital", "Urgency", "Status", CLR_RESET);
    printDivider(94);
    for (int i = 0; i < dngPlateletCount; i++) {
        const char *uClr = (dngStrCaseCmp(dngPlateletReqs[i].urgency, "Critical") == 0)
                           ? CLR_BRIGHT_RED : CLR_TH_ACCENT;
        const char *sClr = (dngStrCaseCmp(dngPlateletReqs[i].status, "Fulfilled") == 0)
                           ? CLR_BRIGHT_GREEN : CLR_TH_PRIMARY;
        printf(" %-5d | %-16s | %s%-5s%s | %-4d | %-28s | %s%-9s%s | %s%-11s%s\n",
               dngPlateletReqs[i].sosId, dngPlateletReqs[i].patientName,
               CLR_BRIGHT_RED, dngPlateletReqs[i].bloodGroup, CLR_RESET,
               dngPlateletReqs[i].bagsNeeded, dngPlateletReqs[i].hospitalName,
               uClr, dngPlateletReqs[i].urgency, CLR_RESET,
               sClr, dngPlateletReqs[i].status, CLR_RESET);
    }
    printDivider(94);
    printf(" %s[1]%s %sPost New Urgent Platelet / Blood SOS Request%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
    printf(" %s[2]%s %sView Matched Donor Details for Active SOS%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
    printf("\n %s[0]%s %sBack%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
    printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);

    int opt = dngReadInt();
    if (opt == 1) {
        if (dngPlateletCount >= DNG_MAX_PLATELET_REQ) {
            printf(" %s[Error]: SOS queue full.%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
            return;
        }
        dngPlateletReqs[dngPlateletCount].sosId = 501 + dngPlateletCount;

        printf(" Patient Full Name: ");
        dngReadCleanLine(dngPlateletReqs[dngPlateletCount].patientName, sizeof(dngPlateletReqs[dngPlateletCount].patientName));

        printf(" Required Blood Group (A+, A-, B+, B-, O+, O-, AB+, AB-): ");
        dngReadCleanLine(dngPlateletReqs[dngPlateletCount].bloodGroup, sizeof(dngPlateletReqs[dngPlateletCount].bloodGroup));

        printf(" Platelet / Blood Bags Needed: ");
        int bags = dngReadInt();
        dngPlateletReqs[dngPlateletCount].bagsNeeded = (bags > 0) ? bags : 1;

        printf(" Hospital Name & Ward: ");
        dngReadCleanLine(dngPlateletReqs[dngPlateletCount].hospitalName, sizeof(dngPlateletReqs[dngPlateletCount].hospitalName));

        printf(" Attendant Contact Number: ");
        dngReadCleanLine(dngPlateletReqs[dngPlateletCount].contactPhone, sizeof(dngPlateletReqs[dngPlateletCount].contactPhone));

        printf(" Urgency Level (Critical / Urgent / Moderate): ");
        dngReadCleanLine(dngPlateletReqs[dngPlateletCount].urgency, sizeof(dngPlateletReqs[dngPlateletCount].urgency));

        strcpy(dngPlateletReqs[dngPlateletCount].matchedDonor, "Unassigned");
        strcpy(dngPlateletReqs[dngPlateletCount].status, "Pending");
        dngPlateletCount++;
        dngSavePlateletReqs();
        dngAuditLog("Citizen", "Post-Platelet-SOS", dngPlateletReqs[dngPlateletCount - 1].patientName);

        printf("\n %s[URGENT SOS POSTED]: Request #%d is now live for Volunteers, Donors & Admin!%s\n",
               CLR_BRIGHT_GREEN, dngPlateletReqs[dngPlateletCount - 1].sosId, CLR_RESET);
        pauseScreen();
    } else if (opt == 2) {
        printf("\n %s--- MATCHED DONOR CONTACT DETAILS ---%s\n", CLR_TH_ACCENT, CLR_RESET);
        for (int i = 0; i < dngPlateletCount; i++) {
            printf(" %sSOS#%d%s (%s | %s): Status = %s | Donor = %s | Attendant = %s\n",
                   CLR_TH_PRIMARY, dngPlateletReqs[i].sosId, CLR_RESET,
                   dngPlateletReqs[i].patientName, dngPlateletReqs[i].bloodGroup,
                   dngPlateletReqs[i].status, dngPlateletReqs[i].matchedDonor,
                   dngPlateletReqs[i].contactPhone);
        }
        pauseScreen();
    }
}

static void dngFeverDayMonitor(void)
{
    clearScreen();
    printHeaderBox("PLATELET & FEVER-DAY RISK MONITOR", "Clinical Phase Tracker (Days 1-7) & Safe Care Guide");

    printf(" Enter Current Day of Fever (1 to 7+): ");
    int feverDay = dngReadInt();
    if (feverDay < 1) feverDay = 1;

    printf(" Enter Latest CBC Platelet Count (per uL, e.g. 120000 or 45000): ");
    long platelets = dngReadLong();
    if (platelets < 0) platelets = 150000;

    printf("\n");
    printDivider(70);
    printf(" %sCLINICAL PHASE & PLATELET ASSESSMENT:%s\n", CLR_TH_ACCENT, CLR_RESET);

    if (feverDay >= 3 && feverDay <= 6) {
        printf("  %s[!] FEVER PHASE (Day %d): CRITICAL DEFERVESCENCE WINDOW!%s\n", CLR_BRIGHT_RED, feverDay, CLR_RESET);
        printf("      Plasma leakage and sudden platelet drop occur most often on Days 3-6.\n");
    } else if (feverDay <= 2) {
        printf("  %s[*] FEVER PHASE (Day %d):%s Febrile Phase — Get Dengue NS1 Antigen Test done today.\n",
               CLR_TH_PRIMARY, feverDay, CLR_RESET);
    } else {
        printf("  %s[+] FEVER PHASE (Day %d):%s Recovery Phase — Continue hydration & follow-up CBC.\n",
               CLR_BRIGHT_GREEN, feverDay, CLR_RESET);
    }

    if (platelets < 20000) {
        printf("  %s[EMERGENCY] Platelet (%ld/uL): SEVERE THROMBOCYTOPENIA (<20,000)!%s\n", CLR_BRIGHT_RED, platelets, CLR_RESET);
        printf("              ACTION: Immediate hospital admission & transfusion evaluation!\n");
    } else if (platelets < 50000) {
        printf("  %s[HIGH RISK] Platelet (%ld/uL): CRITICAL ZONE (<50,000)!%s\n", CLR_BRIGHT_RED, platelets, CLR_RESET);
        printf("              ACTION: Visit Dedicated Dengue Hospital immediately for daily CBC & IV fluids.\n");
    } else if (platelets < 100000) {
        printf("  %s[MODERATE]  Platelet (%ld/uL): WARNING ZONE (<100,000).%s\n", CLR_TH_ACCENT, platelets, CLR_RESET);
        printf("              ACTION: Consult a physician today, repeat CBC every 24h, watch for bleeding.\n");
    } else {
        printf("  %s[STABLE]    Platelet (%ld/uL): Safe Monitoring Range (>=100,000).%s\n", CLR_BRIGHT_GREEN, platelets, CLR_RESET);
    }

    printf("\n %sSAFE HOME CARE & MEDICINE DO'S / DON'TS:%s\n", CLR_TH_PRIMARY, CLR_RESET);
    printf("  %s[DO]%s    Take ONLY Paracetamol (Napa/Ace) for fever as prescribed by a doctor.\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("  %s[DO]%s    Drink 2.5 - 3L fluids daily (ORSaline, coconut water, soup, juice).\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("  %s[DO]%s    Sleep inside a mosquito net to stop Aedes spread to family.\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("  %s[DON'T]%s STRICTLY AVOID NSAIDs, Aspirin, Ibuprofen, Diclofenac, Ketorolac, or Steroids!\n", CLR_BRIGHT_RED, CLR_RESET);
    printDivider(70);
    pauseScreen();
}

/* ---------------- ADMIN FUNCTIONS (role == 1) ---------------- */
static void dngViewReportsAdmin(void)
{
    clearScreen();
    printHeaderBox("[ADMIN] DENGUE & DIRTY-WATER REPORTS", "Submitted Citizen & Field Outbreak Logs");
    printf(" %s--- Stagnant Water Reports (%d) ---%s\n", CLR_TH_ACCENT, dngWaterCount, CLR_RESET);
    for (int i = 0; i < dngWaterCount; i++) {
        printf(" %s[%d]%s %-34s | Status: %-8s | Verified: %-12s | %s\n",
               CLR_TH_PRIMARY, dngWaterReports[i].reportId, CLR_RESET,
               dngWaterReports[i].location, dngWaterReports[i].status,
               dngWaterReports[i].verifiedBy, dngWaterReports[i].description);
    }
    if (dngWaterCount == 0) printf(" %sNo dirty water reports filed yet.%s\n", CLR_DIM, CLR_RESET);

    printf("\n %s--- Dengue Location Reports (%d) ---%s\n", CLR_TH_ACCENT, dngAreaCount, CLR_RESET);
    for (int i = 0; i < dngAreaCount; i++) {
        printf(" %s[%d]%s %-24s | Cases: %-3d | Risk: %-15s | %s\n",
               CLR_TH_PRIMARY, dngAreaReports[i].areaId, CLR_RESET,
               dngAreaReports[i].areaName, dngAreaReports[i].casesCount,
               dngAreaReports[i].riskLevel, dngAreaReports[i].details);
    }
    if (dngAreaCount == 0) printf(" %sNo dengue area reports filed yet.%s\n", CLR_DIM, CLR_RESET);
    pauseScreen();
}

static void dngManageRiskAreas(void)
{
    clearScreen();
    printHeaderBox("[ADMIN] CATEGORIZE LOCATION RISK LEVEL", "Dengue Hotspot Classification");
    if (dngAreaCount == 0) {
        printf(" %sNo location reports available.%s\n", CLR_DIM, CLR_RESET);
        pauseScreen();
        return;
    }

    for (int i = 0; i < dngAreaCount; i++) {
        printf(" %s[%d]%s %-26s | Cases: %-3d | Current: %s%s%s\n",
               CLR_TH_PRIMARY, i + 1, CLR_RESET,
               dngAreaReports[i].areaName, dngAreaReports[i].casesCount,
               CLR_TH_ACCENT, dngAreaReports[i].riskLevel, CLR_RESET);
    }

    printf("\n %sSelect Location Number to Categorize (0 to exit):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    int choice = dngReadInt();
    if (choice > 0 && choice <= dngAreaCount) {
        printf("\n Select Risk Category for '%s':\n", dngAreaReports[choice - 1].areaName);
        printf("  %s[1]%s High Risk\n", CLR_TH_PRIMARY, CLR_RESET);
        printf("  %s[2]%s Moderate Risk\n", CLR_TH_PRIMARY, CLR_RESET);
        printf("  %s[3]%s Low Risk\n", CLR_TH_PRIMARY, CLR_RESET);
        printf("  %s[4]%s Cleaned / Safe\n", CLR_TH_PRIMARY, CLR_RESET);
        printf(" %sEnter choice (1-4):%s ", CLR_BRIGHT_WHITE, CLR_RESET);

        int catChoice = dngReadInt();
        switch (catChoice) {
            case 1: strcpy(dngAreaReports[choice - 1].riskLevel, "High Risk"); break;
            case 2: strcpy(dngAreaReports[choice - 1].riskLevel, "Moderate Risk"); break;
            case 3: strcpy(dngAreaReports[choice - 1].riskLevel, "Low Risk"); break;
            case 4: strcpy(dngAreaReports[choice - 1].riskLevel, "Cleaned / Safe"); break;
            default: printf(" %sInvalid category selection.%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); return;
        }
        dngSaveAreaReports();
        dngAuditLog("Admin", "Categorize-Risk-Area", dngAreaReports[choice - 1].areaName);
        printf("\n %s[Success]: Location categorized as '%s'!%s\n",
               CLR_BRIGHT_GREEN, dngAreaReports[choice - 1].riskLevel, CLR_RESET);
    }
    pauseScreen();
}

static void dngManageDonorsAdmin(void)
{
    clearScreen();
    printHeaderBox("[ADMIN] MANAGE BLOOD DONOR RECORDS", "Dengue Blood & Platelet Database");
    printf(" %s[1]%s %sRegister New Donor%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
    printf(" %s[2]%s %sView All Registered Donors (%d)%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, dngDonorCount, CLR_RESET);
    printf("\n %s[0]%s %sBack%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
    printDivider(70);
    printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);

    int ch = dngReadInt();
    if (ch <= 0) return;

    if (ch == 1) {
        dngRegisterAsDonor();
    } else if (ch == 2) {
        printf("\n %sAll Registered Donors:%s\n", CLR_TH_ACCENT, CLR_RESET);
        printDivider(90);
        printf(" %s%-14s | %-18s | %-6s | %-14s | %-24s%s\n",
               CLR_BRIGHT_WHITE, "Username", "Full Name", "Blood", "Phone", "Location", CLR_RESET);
        printDivider(90);
        for (int i = 0; i < dngDonorCount; i++) {
            printf(" %-14s | %-18s | %s%-6s%s | %-14s | %-24s\n",
                   dngDonors[i].username, dngDonors[i].fullName,
                   CLR_BRIGHT_RED, dngDonors[i].bloodGroup, CLR_RESET,
                   dngDonors[i].phone, dngDonors[i].area);
        }
        pauseScreen();
    }
}

static void dngAssignVolunteersAdmin(void)
{
    clearScreen();
    printHeaderBox("[ADMIN] ASSIGN FOGGING / CLEANING TASKS", "Dispatch Vector Control Teams");
    if (dngTaskCount >= DNG_MAX_TASKS) {
        printf(" %s[Error]: Task queue full.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    dngTasks[dngTaskCount].taskId = 101 + dngTaskCount;
    printf(" Target Location / Address: ");
    dngReadCleanLine(dngTasks[dngTaskCount].areaName, sizeof(dngTasks[dngTaskCount].areaName));

    printf(" Task Type (Fogging Spray / Mosquito Cleaning / Larvicide Drive): ");
    dngReadCleanLine(dngTasks[dngTaskCount].taskType, sizeof(dngTasks[dngTaskCount].taskType));

    printf(" Assign Volunteer Username: ");
    dngReadCleanLine(dngTasks[dngTaskCount].assignedVolunteer, sizeof(dngTasks[dngTaskCount].assignedVolunteer));

    strcpy(dngTasks[dngTaskCount].status, "Pending");
    strcpy(dngTasks[dngTaskCount].completionNotes, "Awaiting field action");
    dngTaskCount++;
    dngSaveTasks();
    dngAuditLog("Admin", "Assign-Dengue-Task", dngTasks[dngTaskCount - 1].areaName);

    printf("\n %s[Success]: Task #%d assigned and saved!%s\n",
           CLR_BRIGHT_GREEN, dngTasks[dngTaskCount - 1].taskId, CLR_RESET);
    pauseScreen();
}

static void dngManageWarningsAdmin(void)
{
    clearScreen();
    printHeaderBox("[ADMIN] MANAGE DENGUE WARNINGS", "Broadcast Dengue Prevention Alert");
    printf(" Current Warning: %s%s%s\n\n", CLR_TH_ACCENT, dngCentralWarning, CLR_RESET);
    printf(" Enter New Dengue Warning / Alert Message: ");
    dngReadCleanLine(dngCentralWarning, sizeof(dngCentralWarning));

    dngSaveWarning();
    dngAuditLog("Admin", "Update-Dengue-Warning", dngCentralWarning);
    printf("\n %s[Success]: Warning message updated & persisted!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    pauseScreen();
}

static void dngUpdateTaskStatusAdmin(void)
{
    clearScreen();
    printHeaderBox("[ADMIN] UPDATE TASK STATUS", "Fogging & Mosquito Control Operations");
    for (int i = 0; i < dngTaskCount; i++) {
        printf(" %sID:%d%s | %-22s | %-17s | Vol: %-12s | Status: %s\n",
               CLR_TH_PRIMARY, dngTasks[i].taskId, CLR_RESET,
               dngTasks[i].areaName, dngTasks[i].taskType, dngTasks[i].assignedVolunteer, dngTasks[i].status);
    }

    printf("\n %sEnter Task ID to update (0 to cancel):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    int id = dngReadInt();
    if (id <= 0) return;

    for (int i = 0; i < dngTaskCount; i++) {
        if (dngTasks[i].taskId == id) {
            printf(" Enter New Status (Pending / In Progress / Completed): ");
            dngReadCleanLine(dngTasks[i].status, sizeof(dngTasks[i].status));
            dngSaveTasks();
            dngAuditLog("Admin", "Update-Task-Status", dngTasks[i].status);
            printf("\n %s[Success]: Task status updated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
            pauseScreen();
            return;
        }
    }
    printf(" %s[Error]: Task ID not found.%s\n", CLR_BRIGHT_RED, CLR_RESET);
    pauseScreen();
}

static void dngOutbreakAnalyticsAdmin(void)
{
    int totalCases = 0, redZones = 0, pendingWater = 0;
    int totalGenBeds = 0, totalIcuBeds = 0;
    int activePlatelet = 0, completedFogging = 0;

    for (int i = 0; i < dngAreaCount; i++) {
        totalCases += dngAreaReports[i].casesCount;
        if (dngStrCaseCmp(dngAreaReports[i].riskLevel, "High Risk") == 0) redZones++;
    }
    for (int i = 0; i < dngWaterCount; i++) {
        if (dngStrCaseCmp(dngWaterReports[i].status, "Reported") == 0) pendingWater++;
    }
    for (int i = 0; i < dngHospitalCount; i++) {
        totalGenBeds += dngHospitals[i].generalBedsAvailable;
        totalIcuBeds += dngHospitals[i].icuBedsAvailable;
    }
    for (int i = 0; i < dngPlateletCount; i++) {
        if (dngStrCaseCmp(dngPlateletReqs[i].status, "Fulfilled") != 0) activePlatelet++;
    }
    for (int i = 0; i < dngFoggingCount; i++) {
        if (dngStrCaseCmp(dngFogging[i].status, "Completed") == 0) completedFogging++;
    }

    int foggingPct = (dngFoggingCount > 0) ? (completedFogging * 100 / dngFoggingCount) : 0;

    clearScreen();
    printHeaderBox("[ADMIN] LIVE DENGUE OUTBREAK ANALYTICS", "Real-Time Case Load, Bed Capacity & Fogging Telemetry");
    printf("  1. Total Active Reported Cases     : %s%d cases%s across %d monitored zones\n",
           CLR_BRIGHT_WHITE, totalCases, CLR_RESET, dngAreaCount);
    printf("  2. Red-Zone (High Risk) Areas      : %s%d zones%s\n", CLR_BRIGHT_RED, redZones, CLR_RESET);
    printf("  3. Pending Dirty-Water Reports     : %s%d unverified%s (Total: %d)\n",
           CLR_TH_ACCENT, pendingWater, CLR_RESET, dngWaterCount);
    printf("  4. Available Hospital Dengue Beds  : %s%d General%s | %s%d ICU%s\n",
           CLR_BRIGHT_GREEN, totalGenBeds, CLR_RESET, CLR_TH_PRIMARY, totalIcuBeds, CLR_RESET);
    printf("  5. Active Platelet / Blood SOS     : %s%d open request(s)%s\n", CLR_BRIGHT_RED, activePlatelet, CLR_RESET);
    printf("  6. Registered Blood Donors         : %s%d active donors%s\n", CLR_BRIGHT_GREEN, dngDonorCount, CLR_RESET);
    printf("  7. Fogging & Larvicide Completion  : ");
    printProgressBar(foggingPct, 20, 0);
    printf(" (%d/%d drives)\n", completedFogging, dngFoggingCount);
    printDivider(70);
    pauseScreen();
}

static void dngManageHospitalsAdmin(void)
{
    clearScreen();
    printHeaderBox("[ADMIN] HOSPITAL BED, ICU & NS1 TEST MANAGER", "Update Live Capacity or Register New Center");
    for (int i = 0; i < dngHospitalCount; i++) {
        printf(" %sID:%d%s | %-32s | %-16s | Gen:%-3d | ICU:%-2d | [%s]\n",
               CLR_TH_PRIMARY, dngHospitals[i].hospitalId, CLR_RESET,
               dngHospitals[i].name, dngHospitals[i].area,
               dngHospitals[i].generalBedsAvailable, dngHospitals[i].icuBedsAvailable,
               dngHospitals[i].bedStatus);
    }
    printDivider(90);
    printf(" %s[1]%s %sUpdate Live General / ICU Bed Availability%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
    printf(" %s[2]%s %sAdd New Dedicated Dengue Hospital / Test Center%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
    printf("\n %s[0]%s %sBack%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
    printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);

    int choice = dngReadInt();
    if (choice == 1) {
        printf(" Enter Hospital ID to update: ");
        int id = dngReadInt();
        for (int i = 0; i < dngHospitalCount; i++) {
            if (dngHospitals[i].hospitalId == id) {
                printf(" New General Beds Available: ");
                int gb = dngReadInt();
                dngHospitals[i].generalBedsAvailable = (gb >= 0) ? gb : 0;

                printf(" New ICU Beds Available: ");
                int ib = dngReadInt();
                dngHospitals[i].icuBedsAvailable = (ib >= 0) ? ib : 0;

                printf(" Overall Bed Status (Available / Limited / Full): ");
                dngReadCleanLine(dngHospitals[i].bedStatus, sizeof(dngHospitals[i].bedStatus));
                dngSaveHospitals();
                dngAuditLog("Admin", "Update-Hospital-Beds", dngHospitals[i].name);
                printf("\n %s[Success]: Hospital bed availability updated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
                pauseScreen();
                return;
            }
        }
        printf(" %s[Error]: Hospital ID not found.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
    } else if (choice == 2) {
        if (dngHospitalCount >= DNG_MAX_HOSPITALS) {
            printf(" %s[Error]: Hospital directory full.%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
            return;
        }
        dngHospitals[dngHospitalCount].hospitalId = dngHospitalCount + 1;

        printf(" Hospital / Diagnostic Center Name: ");
        dngReadCleanLine(dngHospitals[dngHospitalCount].name, sizeof(dngHospitals[dngHospitalCount].name));

        printf(" Area / Thana: ");
        dngReadCleanLine(dngHospitals[dngHospitalCount].area, sizeof(dngHospitals[dngHospitalCount].area));

        printf(" General Dengue Beds Available: ");
        int gb = dngReadInt();
        dngHospitals[dngHospitalCount].generalBedsAvailable = (gb >= 0) ? gb : 0;

        printf(" ICU Beds Available: ");
        int ib = dngReadInt();
        dngHospitals[dngHospitalCount].icuBedsAvailable = (ib >= 0) ? ib : 0;

        printf(" Bed Status (Available / Limited / Full): ");
        dngReadCleanLine(dngHospitals[dngHospitalCount].bedStatus, sizeof(dngHospitals[dngHospitalCount].bedStatus));

        printf(" NS1 / CBC Test Availability & Fee Info: ");
        dngReadCleanLine(dngHospitals[dngHospitalCount].ns1TestInfo, sizeof(dngHospitals[dngHospitalCount].ns1TestInfo));

        printf(" Emergency Hotline: ");
        dngReadCleanLine(dngHospitals[dngHospitalCount].hotline, sizeof(dngHospitals[dngHospitalCount].hotline));

        dngHospitalCount++;
        dngSaveHospitals();
        dngAuditLog("Admin", "Add-Dengue-Hospital", dngHospitals[dngHospitalCount - 1].name);
        printf("\n %s[Success]: Hospital added to directory!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
        pauseScreen();
    }
}

static void dngPublishFoggingAdmin(void)
{
    clearScreen();
    printHeaderBox("[ADMIN] FOGGING & LARVICIDE SCHEDULE PUBLISHER", "Public Vector Control Feed");
    for (int i = 0; i < dngFoggingCount; i++) {
        printf(" %sID:%d%s | %-28s | %-21s | %-20s | [%s]\n",
               CLR_TH_PRIMARY, dngFogging[i].scheduleId, CLR_RESET,
               dngFogging[i].wardOrArea, dngFogging[i].sprayDate,
               dngFogging[i].assignedTeam, dngFogging[i].status);
    }
    printDivider(90);
    printf(" %s[1]%s %sPublish New Spray / Fogging Schedule%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
    printf(" %s[2]%s %sMark Existing Drive as Completed%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
    printf("\n %s[0]%s %sBack%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
    printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);

    int choice = dngReadInt();
    if (choice == 1) {
        if (dngFoggingCount >= DNG_MAX_FOGGING_SCHED) {
            printf(" %s[Error]: Schedule table full.%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
            return;
        }
        dngFogging[dngFoggingCount].scheduleId = 301 + dngFoggingCount;

        printf(" Ward / Area Name (e.g. Mirpur-10 Ward 3): ");
        dngReadCleanLine(dngFogging[dngFoggingCount].wardOrArea, sizeof(dngFogging[dngFoggingCount].wardOrArea));

        printf(" Scheduled Date & Time (e.g. 2026-12-08 08:30 AM): ");
        dngReadCleanLine(dngFogging[dngFoggingCount].sprayDate, sizeof(dngFogging[dngFoggingCount].sprayDate));

        printf(" Assigned Squad / Team: ");
        dngReadCleanLine(dngFogging[dngFoggingCount].assignedTeam, sizeof(dngFogging[dngFoggingCount].assignedTeam));

        printf(" Drive Type (Adulticide Fogging / Larvicide Spray): ");
        dngReadCleanLine(dngFogging[dngFoggingCount].driveType, sizeof(dngFogging[dngFoggingCount].driveType));

        strcpy(dngFogging[dngFoggingCount].status, "Scheduled");
        dngFoggingCount++;
        dngSaveFogging();
        dngAuditLog("Admin", "Publish-Fogging-Schedule", dngFogging[dngFoggingCount - 1].wardOrArea);

        printf("\n %s[Success]: Schedule #%d published live!%s\n",
               CLR_BRIGHT_GREEN, dngFogging[dngFoggingCount - 1].scheduleId, CLR_RESET);
        pauseScreen();
    } else if (choice == 2) {
        printf(" Enter Schedule ID to mark Completed: ");
        int sid = dngReadInt();
        int found = 0;
        for (int i = 0; i < dngFoggingCount; i++) {
            if (dngFogging[i].scheduleId == sid) {
                found = 1;
                strcpy(dngFogging[i].status, "Completed");
                dngSaveFogging();
                dngAuditLog("Admin", "Complete-Fogging-Drive", dngFogging[i].wardOrArea);
                printf("\n %s[Success]: Drive #%d marked Completed!%s\n", CLR_BRIGHT_GREEN, sid, CLR_RESET);
                break;
            }
        }
        if (!found) printf(" %s[Error]: Schedule ID not found.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
    }
}

static void dngManagePlateletSOS(const char *actorRole)
{
    clearScreen();
    char hdr[80];
    snprintf(hdr, sizeof(hdr), "[%s] PLATELET & BLOOD SOS COORDINATOR", actorRole);
    printHeaderBox(hdr, "Match Donors & Track Fulfillment (Pending -> Matched -> Fulfilled)");

    for (int i = 0; i < dngPlateletCount; i++) {
        printf(" %sSOS#%d%s | %-15s | %s%-4s%s (%d bags) | %-24s | Donor: %-20s | [%s]\n",
               CLR_TH_PRIMARY, dngPlateletReqs[i].sosId, CLR_RESET,
               dngPlateletReqs[i].patientName,
               CLR_BRIGHT_RED, dngPlateletReqs[i].bloodGroup, CLR_RESET,
               dngPlateletReqs[i].bagsNeeded, dngPlateletReqs[i].hospitalName,
               dngPlateletReqs[i].matchedDonor, dngPlateletReqs[i].status);
    }
    printDivider(94);
    printf(" %sEnter SOS# to Match Donor / Update Status (0 to back):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    int id = dngReadInt();
    if (id <= 0) return;

    for (int i = 0; i < dngPlateletCount; i++) {
        if (dngPlateletReqs[i].sosId == id) {
            printf("\n %sMatching Available Donors for [%s]:%s\n", CLR_TH_ACCENT, dngPlateletReqs[i].bloodGroup, CLR_RESET);
            for (int d = 0; d < dngDonorCount; d++) {
                if (dngDonors[d].isAvailable &&
                    (dngStrCaseCmp(dngDonors[d].bloodGroup, dngPlateletReqs[i].bloodGroup) == 0 ||
                     dngStrCaseCmp(dngDonors[d].bloodGroup, "O-") == 0)) {
                    printf("  -> %s[%d]%s %s (%s) | Area: %s | Phone: %s\n",
                           CLR_TH_PRIMARY, d + 1, CLR_RESET,
                           dngDonors[d].fullName, dngDonors[d].bloodGroup,
                           dngDonors[d].area, dngDonors[d].phone);
                }
            }

            printf("\n %s[1]%s Match Donor from List & Set 'Matched'\n", CLR_TH_PRIMARY, CLR_RESET);
            printf(" %s[2]%s Mark Request as 'Fulfilled'\n", CLR_TH_PRIMARY, CLR_RESET);
            printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
            int act = dngReadInt();
            if (act == 1) {
                printf(" Enter Donor Number from above (1-%d): ", dngDonorCount);
                int dIdx = dngReadInt();
                if (dIdx >= 1 && dIdx <= dngDonorCount) {
                    snprintf(dngPlateletReqs[i].matchedDonor, sizeof(dngPlateletReqs[i].matchedDonor),
                             "%s (%s)", dngDonors[dIdx - 1].fullName, dngDonors[dIdx - 1].phone);
                    strcpy(dngPlateletReqs[i].status, "Matched");
                    dngSavePlateletReqs();
                    dngAuditLog(actorRole, "Match-Platelet-Donor", dngPlateletReqs[i].patientName);
                    printf("\n %s[Success]: Donor matched & SOS#%d updated to 'Matched'!%s\n",
                           CLR_BRIGHT_GREEN, id, CLR_RESET);
                }
            } else if (act == 2) {
                strcpy(dngPlateletReqs[i].status, "Fulfilled");
                dngSavePlateletReqs();
                dngAuditLog(actorRole, "Fulfill-Platelet-SOS", dngPlateletReqs[i].patientName);
                printf("\n %s[Success]: SOS#%d marked as 'Fulfilled'!%s\n", CLR_BRIGHT_GREEN, id, CLR_RESET);
            }
            pauseScreen();
            return;
        }
    }
    printf(" %s[Error]: SOS#%d not found.%s\n", CLR_BRIGHT_RED, id, CLR_RESET);
    pauseScreen();
}

/* ---------------- VOLUNTEER FUNCTIONS (role == 3) ---------------- */
static void dngViewAssignedTasksVol(void)
{
    clearScreen();
    printHeaderBox("[VOLUNTEER] ASSIGNED DENGUE TASKS", "Fogging & Mosquito Cleaning Queue");
    for (int i = 0; i < dngTaskCount; i++) {
        printf(" %sTask #%d%s | %-22s | %-17s | Vol: %-12s | Status: %s\n",
               CLR_TH_PRIMARY, dngTasks[i].taskId, CLR_RESET,
               dngTasks[i].areaName, dngTasks[i].taskType,
               dngTasks[i].assignedVolunteer, dngTasks[i].status);
    }
    pauseScreen();
}

static void dngViewAreaReportsVol(void)
{
    clearScreen();
    printHeaderBox("[VOLUNTEER] DENGUE-AFFECTED LOCATIONS", "Reported Outbreak Zones");
    for (int i = 0; i < dngAreaCount; i++) {
        printf(" %s[%d]%s %-25s | Cases: %-3d | Risk: %-15s | %s\n",
               CLR_TH_PRIMARY, dngAreaReports[i].areaId, CLR_RESET,
               dngAreaReports[i].areaName, dngAreaReports[i].casesCount,
               dngAreaReports[i].riskLevel, dngAreaReports[i].details);
    }
    if (dngAreaCount == 0) printf(" %sNo location reports filed yet.%s\n", CLR_DIM, CLR_RESET);
    pauseScreen();
}

static void dngUpdateCleaningVol(void)
{
    clearScreen();
    printHeaderBox("[VOLUNTEER] UPDATE CLEANING / FOGGING STATUS", "Live Field Task Progress");
    for (int i = 0; i < dngTaskCount; i++) {
        printf(" %sID:%d%s | %-24s | %-17s | Current: %s\n",
               CLR_TH_PRIMARY, dngTasks[i].taskId, CLR_RESET,
               dngTasks[i].areaName, dngTasks[i].taskType, dngTasks[i].status);
    }

    printf("\n %sEnter Task ID you worked on (0 to cancel):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    int id = dngReadInt();
    if (id <= 0) return;

    for (int i = 0; i < dngTaskCount; i++) {
        if (dngTasks[i].taskId == id) {
            printf(" Set Status (In Progress / Completed): ");
            dngReadCleanLine(dngTasks[i].status, sizeof(dngTasks[i].status));
            dngSaveTasks();
            dngAuditLog("Volunteer", "Update-Cleaning-Status", dngTasks[i].areaName);
            printf("\n %s[Success]: Task update saved!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
            pauseScreen();
            return;
        }
    }
    printf(" %s[Error]: Task ID not found.%s\n", CLR_BRIGHT_RED, CLR_RESET);
    pauseScreen();
}

static void dngSubmitTaskReportVol(void)
{
    clearScreen();
    printHeaderBox("[VOLUNTEER] SUBMIT TASK COMPLETION REPORT", "Close Completed Field Operation");

    printf(" Enter Completed Task ID (0 to cancel): ");
    int id = dngReadInt();
    if (id <= 0) return;

    char notes[120];
    printf(" Enter Task Completion Notes / Feedback: ");
    dngReadCleanLine(notes, sizeof(notes));

    int found = 0;
    for (int i = 0; i < dngTaskCount; i++) {
        if (dngTasks[i].taskId == id) {
            found = 1;
            strcpy(dngTasks[i].status, "Completed");
            strcpy(dngTasks[i].completionNotes, notes);
            dngSaveTasks();
            dngAuditLog("Volunteer", "Submit-Completion-Report", notes);
            break;
        }
    }
    if (found) {
        printf("\n %s[Success]: Completion report filed for Task #%d!%s\n", CLR_BRIGHT_GREEN, id, CLR_RESET);
    } else {
        printf("\n %s[Error]: Task #%d not found.%s\n", CLR_BRIGHT_RED, id, CLR_RESET);
    }
    pauseScreen();
}

static void dngVerifyWaterVol(void)
{
    clearScreen();
    printHeaderBox("[VOLUNTEER] VERIFY & CLEAR STAGNANT WATER", "Workflow: Reported -> Sprayed -> Cleared");
    for (int i = 0; i < dngWaterCount; i++) {
        printf(" %sID:%d%s | %-36s | Status: %-9s | Verified: %-12s\n",
               CLR_TH_PRIMARY, dngWaterReports[i].reportId, CLR_RESET,
               dngWaterReports[i].location, dngWaterReports[i].status, dngWaterReports[i].verifiedBy);
    }
    printDivider(90);
    printf(" %sEnter Report ID to inspect/update (0 to back):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    int id = dngReadInt();
    if (id <= 0) return;

    for (int i = 0; i < dngWaterCount; i++) {
        if (dngWaterReports[i].reportId == id) {
            printf(" 1. Reported  |  2. Sprayed (Larvicide)  |  3. Cleared (Drained & Safe): ");
            int st = dngReadInt();
            if (st == 1) strcpy(dngWaterReports[i].status, "Reported");
            else if (st == 2) strcpy(dngWaterReports[i].status, "Sprayed");
            else if (st == 3) strcpy(dngWaterReports[i].status, "Cleared");
            else {
                printf(" %s[Error]: Invalid stage.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
                return;
            }
            strcpy(dngWaterReports[i].verifiedBy, "Volunteer");
            dngSaveWaterReports();
            dngAuditLog("Volunteer", "Verify-Dirty-Water", dngWaterReports[i].location);
            printf("\n %s[Success]: Water Report #%d updated to '%s'!%s\n",
                   CLR_BRIGHT_GREEN, id, dngWaterReports[i].status, CLR_RESET);
            pauseScreen();
            return;
        }
    }
    printf(" %s[Error]: Report ID not found.%s\n", CLR_BRIGHT_RED, CLR_RESET);
    pauseScreen();
}

/* ---------------- PUBLIC DENGUE ROUTER ---------------- */
void dengueMenu(int role)
{
    int choice;
    dngInitData();

    do {
        setUITheme(THEME_DENGUE);
        clearScreen();
        printHeaderBox("DENGUE MANAGEMENT MODULE", "Health & Vector Control  |  Hospitals, Fogging & Platelet SOS");

        int doneTasks = 0, activePlatelet = 0, redZones = 0;
        for (int i = 0; i < dngTaskCount; i++) {
            if (dngStrCaseCmp(dngTasks[i].status, "Completed") == 0) doneTasks++;
        }
        for (int i = 0; i < dngPlateletCount; i++) {
            if (dngStrCaseCmp(dngPlateletReqs[i].status, "Fulfilled") != 0) activePlatelet++;
        }
        for (int i = 0; i < dngAreaCount; i++) {
            if (dngStrCaseCmp(dngAreaReports[i].riskLevel, "High Risk") == 0) redZones++;
        }
        int taskPct = (dngTaskCount > 0) ? (doneTasks * 100) / dngTaskCount : 100;

        printf(" %sLive Status:%s Red Zones: %s%d%s | Platelet SOS: %s%d%s | Beds: %s%d Hosp%s | Tasks: ",
               CLR_DIM, CLR_RESET,
               (redZones > 0 ? CLR_BRIGHT_RED : CLR_BRIGHT_GREEN), redZones, CLR_RESET,
               (activePlatelet > 0 ? CLR_TH_ACCENT : CLR_BRIGHT_GREEN), activePlatelet, CLR_RESET,
               CLR_BRIGHT_WHITE, dngHospitalCount, CLR_RESET);
        printProgressBar(taskPct, 10, 0);
        printf("\n");

        if (role == 1) { /* Admin Menu (10 Options) */
            printf(" %sRole:%s %s[ ADMIN ]%s\n", CLR_DIM, CLR_RESET, CLR_BRIGHT_RED, CLR_RESET);
            printDivider(70);
            printf(" %s[1]%s  %sView Dengue & Dirty-Water Reports%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[2]%s  %sManage & Categorize Location Risk Levels%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[3]%s  %sManage Blood Donor & Platelet Records%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[4]%s  %sAssign Fogging / Cleaning Volunteers%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[5]%s  %sManage Dengue Warnings%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[6]%s  %sUpdate Task Status%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[7]%s  %sDengue Outbreak Analytics Summary%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[8]%s  %sHospital Bed, ICU & NS1 Test Center Manager%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[9]%s  %sFogging & Larvicide Schedule Publisher%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[10]%s %sUrgent Platelet SOS Request Monitor%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf("\n %s[0]%s  %sBack to Central Dashboard%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
            printDivider(70);
            printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);

            choice = dngReadInt();
            switch (choice) {
                case 1: dngViewReportsAdmin(); break;
                case 2: dngManageRiskAreas(); break;
                case 3: dngManageDonorsAdmin(); break;
                case 4: dngAssignVolunteersAdmin(); break;
                case 5: dngManageWarningsAdmin(); break;
                case 6: dngUpdateTaskStatusAdmin(); break;
                case 7: dngOutbreakAnalyticsAdmin(); break;
                case 8: dngManageHospitalsAdmin(); break;
                case 9: dngPublishFoggingAdmin(); break;
                case 10: dngManagePlateletSOS("ADMIN"); break;
                case 0: break;
                default: printf("\n %s[Error]: Invalid choice.%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); break;
            }

        } else if (role == 3) { /* Volunteer Menu (8 Options) */
            printf(" %sRole:%s %s[ VOLUNTEER ]%s\n", CLR_DIM, CLR_RESET, CLR_TH_ACCENT, CLR_RESET);
            printDivider(70);
            printf(" %s[1]%s %sView Assigned Tasks%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[2]%s %sView Dengue-Affected Location Reports%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[3]%s %sUpdate Cleaning / Fogging Status%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[4]%s %sView & Search Blood Donor Records%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[5]%s %sSubmit Task Completion Reports%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[6]%s %sVerify & Clear Dirty-Water Reports%s %s(Reported->Cleared)%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
            printf(" %s[7]%s %sCoordinate Urgent Platelet SOS Requests%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[8]%s %sView Hospital Beds & Fogging Schedule%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf("\n %s[0]%s %sBack to Central Dashboard%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
            printDivider(70);
            printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);

            choice = dngReadInt();
            switch (choice) {
                case 1: dngViewAssignedTasksVol(); break;
                case 2: dngViewAreaReportsVol(); break;
                case 3: dngUpdateCleaningVol(); break;
                case 4: dngSearchBloodDonors(); break;
                case 5: dngSubmitTaskReportVol(); break;
                case 6: dngVerifyWaterVol(); break;
                case 7: dngManagePlateletSOS("VOLUNTEER"); break;
                case 8: dngViewHospitalDirectory(); break;
                case 0: break;
                default: printf("\n %s[Error]: Invalid choice.%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); break;
            }

        } else { /* role == 2: Citizen / Patient Menu (10 Options) */
            printf(" %sRole:%s %s[ CITIZEN / PATIENT ]%s\n", CLR_DIM, CLR_RESET, CLR_BRIGHT_GREEN, CLR_RESET);
            printDivider(70);
            printf(" %s[1]%s  %sSmart Symptom Checker%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[2]%s  %sBasic Dengue Symptom Information%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[3]%s  %sReport Dirty or Stagnant Water%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[4]%s  %sReport Dengue-Affected Location%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[5]%s  %sSearch & Register Blood Donors%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[6]%s  %sView Dengue Awareness Messages%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[7]%s  %sLive Dengue Hotspot & Fogging Schedule Viewer%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[8]%s  %sDengue Hospital, ICU & NS1 Test Directory%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[9]%s  %sEmergency Blood & Platelet SOS Request Board%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
            printf(" %s[10]%s %sPlatelet & Fever-Day Risk Monitor%s %s(Days 1-7 + Safe Care)%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
            printf("\n %s[0]%s  %sBack to Central Dashboard%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
            printDivider(70);
            printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);

            choice = dngReadInt();
            switch (choice) {
                case 1: dngSmartSymptomChecker(); break;
                case 2: dngShowSymptomInfo(); break;
                case 3: dngReportDirtyWater(); break;
                case 4: dngReportAffectedArea(); break;
                case 5: dngSearchBloodDonors(); break;
                case 6: dngViewAwarenessMessages(); break;
                case 7: dngViewHotspotsAndFogging(); break;
                case 8: dngViewHospitalDirectory(); break;
                case 9: dngPlateletSOSBoard(); break;
                case 10: dngFeverDayMonitor(); break;
                case 0: break;
                default: printf("\n %s[Error]: Invalid choice.%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); break;
            }
        }
    } while (choice != 0);

    setUITheme(THEME_MAIN);
}

void dengueMenuUser(struct User *currentUser)
{
    if (currentUser == NULL) return;
    dengueMenu(currentUser->role);
}
/* ---------------- 10. USER FEEDBACK SYSTEM ---------------- */
int isFeatureEnabled(const char key[]);

void manageFeedback(char username[], int role) {
    if (role != 1 && !isFeatureEnabled("feedback_feature")) {
        clearScreen();
        printf("\n%s[Feature Disabled]: Feedback system is currently disabled by Admin.%s\n",
               CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    clearScreen();
    if (role == 1) {
        printHeaderBox("[ADMIN] USER FEEDBACK & SUGGESTION LOGS", "");
        FILE *fp = fopen("feedback.txt", "r");
        char user[30], msg[150];
        int count = 0;

        if (fp != NULL) {
            while (fscanf(fp, " %29[^,],%149[^\n]\n", user, msg) == 2) {
                count++;
                printf(" %s%d.%s [%s%s%s]: %s\n",
                       CLR_CYAN, count, CLR_RESET,
                       CLR_BRIGHT_YELLOW, user, CLR_RESET, msg);
            }
            fclose(fp);
        }
        if (count == 0) {
            printf("\n %s[Info]: No feedback submitted yet.%s\n", CLR_YELLOW, CLR_RESET);
        }
        pauseScreen();
    } else {
        char msg[150];
        printHeaderBox("SUBMIT FEEDBACK OR SUGGESTION",
                       "Help Us Improve SDRM Disaster Response");
        printf(" Enter your feedback: ");
        if (scanf(" %149[^\n]", msg) != 1) msg[0] = '\0';
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        if (msg[0] == '\0') {
            printf("\n%s[Cancelled]: Feedback cannot be empty!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
            return;
        }
        for (int i = 0; msg[i] != '\0'; i++) {
            if (msg[i] == ',') msg[i] = ' ';
        }

        FILE *fp = fopen("feedback.txt", "a");
        if (fp != NULL) {
            fprintf(fp, "%s,%s\n", username, msg);
            fclose(fp);
            logAuditEvent(username, "Submitted User Feedback");
            printf("\n%s[Success]: Feedback recorded. Thank you!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
        }
        pauseScreen();
    }
}
#endif 