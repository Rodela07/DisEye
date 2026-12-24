#include "common.h"
#include "ovi.h"
#include "sdrm_services.h"
#include "campaign_v4.h"
#include "sdrm_intel.h"
#include "rodela.h"
#include "fatiha.h"
#include "volunteer.h"
#include "business_v4.h"
#include "command_v4.h"
#include "diseye_v4.h"

void showDashboard(struct User *currentUser) {
    int choice;
    do {
        setUITheme(THEME_MAIN);
        clearScreen();
        printHeaderBox("SMART DISASTER & RESCUE MANAGEMENT (SDRM)",
                       "Central Command Dashboard  |  v4.5 Sustainability Suite");
        showCentralAlert();
        printDivider(70);

        printf(" %sUser:%s %s%-22s%s | %sRole:%s ",
               CLR_DIM, CLR_RESET,
               CLR_BOLD CLR_BRIGHT_WHITE, currentUser->fullName, CLR_RESET,
               CLR_DIM, CLR_RESET);

        if (currentUser->role == 1)
            printf("%s[ ADMIN ]%s\n", CLR_BOLD CLR_BRIGHT_RED, CLR_RESET);
        else if (currentUser->role == 2)
            printf("%s[ CITIZEN / VICTIM ]%s\n", CLR_BOLD CLR_BRIGHT_GREEN, CLR_RESET);
        else
            printf("%s[ VOLUNTEER ]%s\n", CLR_BOLD CLR_BRIGHT_YELLOW, CLR_RESET);

        printDivider(70);

        // Core Disaster Modules
        printf(" %s-- DISASTER MODULES --%s\n", CLR_TH_ACCENT, CLR_RESET);
        printf(" %s[1]%s Flood Management Module   %s[Natural]%s   %s(Ovi)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_BLUE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s Dengue Management Module  %s[Health]%s    %s(Fatiha)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_GREEN, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[3]%s Fire Management Module    %s[Hazard]%s    %s(Rodela)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_RED, CLR_RESET, CLR_DIM, CLR_RESET);

        // Load Dynamic Modules
        char dynMods[20][50], dynTypes[20][40];
        int dynCount = 0;
        if (currentUser->role == 1 || isFeatureEnabled("dynamic_modules")) {
            FILE *fp = fopen("dynamic_modules.txt", "r");
            if (fp != NULL) {
                while (dynCount < 20 &&
                       fscanf(fp, " %49[^,],%39[^\n]\n", dynMods[dynCount], dynTypes[dynCount]) == 2) {
                    printf(" %s[%d]%s %s Module %s[%s]%s\n",
                           CLR_TH_PRIMARY, 4 + dynCount, CLR_RESET,
                           dynMods[dynCount], CLR_TH_HIGHLIGHT, dynTypes[dynCount], CLR_RESET);
                    dynCount++;
                }
                fclose(fp);
            }
        }

        int optWeather    = 4 + dynCount;
        int optDisEye     = 5 + dynCount;
        int optDonation   = 6 + dynCount;
        int optCampaign   = 7 + dynCount;
        int optCommand    = 8 + dynCount;
        int optVolunteer  = 9 + dynCount;
        int optProfile    = 10 + dynCount;
        int optHelpline   = 11 + dynCount;
        int optFeedback   = 12 + dynCount;
        int optAlert      = 13 + dynCount;
        int optAddMod     = 14 + dynCount;
        int optFeatToggle = 15 + dynCount;
        int optBusiness   = 16 + dynCount;
        int optAudit      = 17 + dynCount;

        int showDonation = (currentUser->role == 1 || isFeatureEnabled("donation_portal"));
        int showCampaign = (currentUser->role == 1 || isFeatureEnabled("public_campaigns"));

        printf("\n %s-- INTELLIGENCE, TOOLS & SERVICES --%s\n", CLR_TH_ACCENT, CLR_RESET);
        printf(" %s[%d]%s Weather, Rainfall & River Monitor %s\n",
               CLR_TH_PRIMARY, optWeather, CLR_RESET, CLR_BRIGHT_BLUE, CLR_RESET);
        printf(" %s[%d]%s DisEye AI Assistant               %s[LIVE BRAIN AI]%s\n",
               CLR_BRIGHT_MAGENTA, optDisEye, CLR_RESET, CLR_BOLD CLR_BRIGHT_GREEN, CLR_RESET);
        if (showDonation) {
            printf(" %s[%d]%s Donation & Fundraising Drives     %s[bKash/Nagad/Card]%s%s\n",
                   CLR_BRIGHT_GREEN, optDonation, CLR_RESET, CLR_TH_HIGHLIGHT, CLR_RESET,
                   (currentUser->role == 1 && !isFeatureEnabled("donation_portal")) ? " [Hidden]" : "");
        }
        if (showCampaign) {
            printf(" %s[%d]%s Public Campaigns & Events         %s[FREE / PAID PASS]%s%s\n",
                   CLR_TH_PRIMARY, optCampaign, CLR_RESET, CLR_TH_HIGHLIGHT, CLR_RESET,
                   (currentUser->role == 1 && !isFeatureEnabled("public_campaigns")) ? " [Hidden]" : "");
        }
        printf(" %s[%d]%s Live Analytics, Lookup & TXT Report %s[SHOWCASE]%s\n",
       CLR_TH_PRIMARY, optCommand, CLR_RESET, CLR_TH_HIGHLIGHT, CLR_RESET);

        printf(" %s[%d]%s Volunteer Command & Training Hub  %s[%s]%s\n",
               CLR_TH_HIGHLIGHT, optVolunteer, CLR_RESET,
               CLR_BOLD CLR_BRIGHT_GREEN,
               (currentUser->role == 1) ? "ADMIN COMMAND" :
               (currentUser->role == 3) ? "FIELD OPS" : "APPLY / TRAINING",
               CLR_RESET);
        printf(" %s[%d]%s My Profile (View / Update Info)\n", CLR_WHITE, optProfile, CLR_RESET);
        printf(" %s[%d]%s Emergency Helpline & Call Center\n", CLR_TH_HIGHLIGHT, optHelpline, CLR_RESET);

        if (currentUser->role == 1) {
            printf("\n %s-- ADMIN CONTROLS & SUSTAINABILITY --%s\n", CLR_BOLD CLR_BRIGHT_RED, CLR_RESET);
            printf(" %s[%d]%s View User Feedback Logs\n", CLR_BRIGHT_RED, optFeedback, CLR_RESET);
            printf(" %s[%d]%s Update Central Pre-Disaster Alert\n", CLR_BRIGHT_RED, optAlert, CLR_RESET);
            printf(" %s[%d]%s + Add New Disaster / Pandemic Module\n", CLR_BRIGHT_RED, optAddMod, CLR_RESET);
            printf(" %s[%d]%s Enable / Disable User Features (9 Toggles)\n", CLR_BRIGHT_RED, optFeatToggle, CLR_RESET);
            printf(" %s[%d]%s B2G / B2B SaaS Licensing & Revenue Console %s[BUSINESS]%s\n",
                   CLR_BRIGHT_GREEN, optBusiness, CLR_RESET, CLR_TH_ACCENT, CLR_RESET);
            printf(" %s[%d]%s View Timestamped System Audit Logs\n", CLR_BRIGHT_RED, optAudit, CLR_RESET);
        } else {
            printf(" %s[%d]%s Submit Feedback or Suggestion\n", CLR_WHITE, optFeedback, CLR_RESET);
        }

        printf("\n %s[0]%s %sLogout%s\n", CLR_BRIGHT_RED, CLR_RESET, CLR_RED, CLR_RESET);
        printDivider(70);
        printf(" %sEnter your choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);

        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            choice = -1;
        }

        if (choice == 1) {
            setUITheme(THEME_FLOOD);
            floodMenu(currentUser->role);
            setUITheme(THEME_MAIN);
        } else if (choice == 2) {
            setUITheme(THEME_DENGUE);
            dengueMenu(currentUser->role);
            setUITheme(THEME_MAIN);
        } else if (choice == 3) {
            setUITheme(THEME_FIRE);
            fireMenu(currentUser->role);
            setUITheme(THEME_MAIN);
        } else if (choice >= 4 && choice < 4 + dynCount) {
            setThemeByCategory(dynTypes[choice - 4]);
            openDynamicModule(dynMods[choice - 4], dynTypes[choice - 4], currentUser->role);
            setUITheme(THEME_MAIN);
        } else if (choice == optWeather) {
            setUITheme(THEME_FLOOD);
            weatherMenu(currentUser->role);
            setUITheme(THEME_MAIN);
        } else if (choice == optDisEye) {
            setUITheme(THEME_AI);
            disEyeV4Menu();
            setUITheme(THEME_MAIN);
        } else if (choice == optDonation && showDonation) {
            donationPortalMenu(currentUser->fullName, currentUser->role);
        } else if (choice == optCampaign && showCampaign) {
            campaignPortalMenu(currentUser->fullName, currentUser->phone, currentUser->role);
        } else if (choice == optCommand) {
            commandCenterV4Menu(currentUser->role);
        } else if (choice == optVolunteer) {
            setUITheme(THEME_FORCE);
            volunteerMenu(currentUser);
            setUITheme(THEME_MAIN);
        } else if (choice == optProfile) {
            manageProfile(currentUser);
        } else if (choice == optHelpline) {
            emergencyDirectory(currentUser->role);
        } else if (choice == optFeedback) {
            manageFeedback(currentUser->username, currentUser->role);
        } else if (currentUser->role == 1 && choice == optAlert) {
            updateCentralAlert();
            logAuditEvent(currentUser->username, "Updated Central Pre-Disaster Alert");
        } else if (currentUser->role == 1 && choice == optAddMod) {
            addDynamicModule();
            logAuditEvent(currentUser->username, "Added New Dynamic Module");
        } else if (currentUser->role == 1 && choice == optFeatToggle) {
            manageFeatureVisibility(currentUser->role);
            logAuditEvent(currentUser->username, "Modified Feature Visibility");
        } else if (currentUser->role == 1 && choice == optBusiness) {
            businessConsoleMenu(currentUser->role);
        } else if (currentUser->role == 1 && choice == optAudit) {
            viewAuditLogs(currentUser->role);
        } else if (choice != 0) {
            printf("\n%s[Error]: Invalid choice!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);

    setUITheme(THEME_MAIN);
    logAuditEvent(currentUser->username, "Logged out");
}

int main() {
    int landingChoice;
    struct User currentUser;

    initConsoleUI();
    seedWeatherPro();
    seedEmbankments();
    svcSeedDonations();
    cmpSeedAllData();
    intelSeedKB();
    volSeedAllData();
    bizSeedAllData();

    loadingScreen("Initializing SDRM v4.5 & DisEye Live Brain");

    do {
        setUITheme(THEME_MAIN);
        clearScreen();
        printHeaderBox("WELCOME TO SMART DISASTER & RESCUE MANAGER",
                       "Bangladesh Emergency Response Portal  |  v4.5 + DisEye AI");
        showCentralAlert();
        printDivider(70);

        int allowDonation = isFeatureEnabled("donation_portal");
        int allowCampaign = isFeatureEnabled("public_campaigns");

     printf(" %s[1]%s %sLogin to System%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        printf(" %s[2]%s %sRegister New Account%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf(" %s[3]%s %sForgot Password%s %s(Reset)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[4]%s %sEmergency Helpline Directory%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf(" %s[5]%s %sWeather Updates & River Danger Levels%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf(" %s[6]%s %sDisEye AI Assistant%s %s[LIVE BRAIN]%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET,
               CLR_BRIGHT_GREEN, CLR_RESET);
        if (allowDonation) {
            printf(" %s[7]%s %sInstant Relief Donation%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        }
        if (allowCampaign) {
            printf(" %s[8]%s %sPublic Campaigns & Events%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        }
       printf(" %s[9]%s %sExport Live Summary Report%s\n",
       CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[0]%s %sExit Application%s\n",
               CLR_BRIGHT_RED, CLR_RESET, CLR_RED, CLR_RESET);

        printDivider(70);
        printf(" %sEnter your choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);

        if (scanf("%d", &landingChoice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            landingChoice = -1;
        }

        switch (landingChoice) {
            case 1:
                if (loginUser(&currentUser)) {
                    logAuditEvent(currentUser.username, "Logged into SDRM");
                    loadingScreen("Verifying Credentials & Loading Dashboard");
                    showDashboard(&currentUser);
                }
                break;

            case 2:
                registerUser();
                break;

            case 3:
                forgotPassword();
                break;

            case 4:
                emergencyDirectory(0);
                break;

            case 5:
                setUITheme(THEME_FLOOD);
                weatherMenu(2);
                setUITheme(THEME_MAIN);
                break;

            case 6:
                setUITheme(THEME_AI);
                disEyeV4Menu();
                setUITheme(THEME_MAIN);
                break;

            case 7:
                if (allowDonation) donationPortalMenu("", 2);
                else {
                    printf("\n%s[Disabled]: Donation Portal is currently disabled by Admin.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                    pauseScreen();
                }
                break;

            case 8:
                if (allowCampaign) campaignPortalMenu("", "", 2);
                else {
                    printf("\n%s[Disabled]: Public Campaigns are currently disabled by Admin.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                    pauseScreen();
                }
                break;

            case 9:
            exportSummaryReportV4();
            break;

            case 0:
                printf("\n%sThank you for using SDRM v4.5 + DisEye AI... Stay Safe!%s\n",
                       CLR_BOLD CLR_BRIGHT_GREEN, CLR_RESET);
                break;

            default:
                printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
        }

    } while (landingChoice != 0);

    return 0;
}