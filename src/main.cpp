/*
 * ============================================================================
 *  DATA STRUCTURES MINI PROJECT — INHA UNIVERSITY IN TASHKENT (SOCIE)
 *  Project : Student Course Registration and Waiting List System
 *  Team    : asxar tamaev
 *  Section : Section 2
 *  Members :
 *    1. U2510049 - Muxamedjanov Artyom
 *    2. U2510042 - Sirazetdinov Asxar
 *    3. U2510017 - Vershkov Yan
 *    4. U2510025 - Bazarov Akbar
 * ============================================================================
 */

#include "cli_menu.h"
#include "registration_system.h"

int main() {
    RegistrationSystem system;
    CliMenu menu(system);
    menu.run();
    return 0;
}
