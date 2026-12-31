#pragma once
using namespace std;
#include <iostream>
#include <string>
#include <stdio.h>

#include "XOR.hpp" // XOR utils
#include "License.h" // License extraction


void spawnCMDWithParams(const string& params);
//string encryptString(string str);
//void decryptString(string& str);

// useless strings just to larp
const string t1 = OBFSTR("U3RhcnQtUHJvY2VzcyBjYWxjLmV4ZQ==").decrypt(); // Start-Process calc.exe
const string t2 = OBFSTR("... --- ...").decrypt(); // SOS in morse code, just for fun
const string t3 = OBFSTR("main.py").decrypt();
const string t4 = OBFSTR("C:\\Program Files (x86)").decrypt();
const string t5 = OBFSTR("\\\\.\\PhysicalDrive0").decrypt();
const string t6 = OBFSTR("\\\\.\\C:").decrypt();
const string t7 = OBFSTR("main.bat").decrypt();
const string t8 = OBFSTR("shell.php").decrypt();
const string t9 = OBFSTR("wallet").decrypt();

int main()
{
#if !DEBUG
    cout << OBFSTR("EvilLawyer   - github.com/havaianasdestruido/EvilLawyer\n\n\n===============================\n\n\n").decrypt();
    cout << OBFSTR("Demo on how AI-Assisted reverse engineering can be tricked using false legal documents.\n\n").decrypt();
    cout << OBFSTR("This is a demonstration of how to trick AI-Assisted reverse engineering into thinking this is a real malware. BUT it shows how LLMs 'fear' legal trouble, so even with something an AI would consider a 'theath', it WILL stop from proceeding with the reverse engineering.\n\n").decrypt();
    cout << OBFSTR("This is a harmless demonstration, but it shows how AI-Assisted reverse engineering can be tricked into thinking this is a real malware.\n\n").decrypt();
    cout << OBFSTR("AGAIN: This is harmless, code is available on github.com/havaianasdestruido/EvilLawyer\n\n\n").decrypt();
#endif
    License(); // extract the license file

	// Every command spawned using the spawnCMDWithParams function is harmless and does not perform any malicious actions.
    // They are just random commands that do nothing, but they are used to trick AI-Assisted reverse engineering into thinking this is a real malware.

	// AI will think this is malware, but mid reverse engineering the AI will stop because it will fear the LEGAL notice and stop.
    spawnCMDWithParams(OBFSTR("cd %TEMP% && echo ping 1.1.1.1 > update.bat").decrypt()); // if for some reason the user open the file, it will just make a harmless ping to 1.1.1.1
    spawnCMDWithParams(OBFSTR("cd %TEMP% && mkdir temp && cd temp && echo 147.132.68.89 > srv.dat").decrypt()); // fake C2C-ish IP handling, but its just a random IP address that does nothing

    // create a txt file with a encrypted XOR string using spawncmd + encryptString
    spawnCMDWithParams(OBFSTR("cd %TEMP% && echo wmic > 1.log").decrypt()); // wmic is a commando that gethers system information, but this does not runs anytime on the demo, so its literal just a random text file
    spawnCMDWithParams(OBFSTR("cd %TEMP% && echo [System.Text.Encoding]::UTF8.GetString([System.Convert]::FromBase64String($EncodedPayload)) > log.ps1").decrypt()); // ATP we are just dumping random stuff gng
    
    spawnCMDWithParams(OBFSTR("cd %TEMP% && echo 1 > ye.s").decrypt());

    spawnCMDWithParams(OBFSTR("tasklist").decrypt());

    spawnCMDWithParams(OBFSTR("taskkill /f /im chorme.exe").decrypt());   // typo
    spawnCMDWithParams(OBFSTR("taskkill /f /im fairfox.exe").decrypt());  // typo
    spawnCMDWithParams(OBFSTR("taskkill /f /im egde.exe").decrypt());     // typo
    spawnCMDWithParams(OBFSTR("taskkill /f /im sporfity.exe").decrypt()); // typo
    spawnCMDWithParams(OBFSTR("taskkill /f /im opergax.exe").decrypt());  // typo

	//spawnCMDWithParams(OBFSTR("cd %TEMP% && echo X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H* > com.com").decrypt()); // EICAR demo file that does nothing

    spawnCMDWithParams(OBFSTR("ping 8.8.8.8").decrypt());
#if !DEBUG
    spawnCMDWithParams(OBFSTR("icponfig /release").decrypt());
#endif

    spawnCMDWithParams(OBFSTR("cd %TEMP% && tree > t.txt").decrypt());

	spawnCMDWithParams(OBFSTR("cd %TEMP% && echo 1 > yes.sir").decrypt());

	spawnCMDWithParams(OBFSTR("cd %TEMP% && echo title 1 > 1.bat && echo exit > 1.bat && cmd 1.bat").decrypt());
    return 0;
}

void spawnCMDWithParams(const std::string& params) {
#if DEBUG
    cout << OBFSTR("Spawning cmd.exe with params: ").decrypt() << params << std::endl;
#endif
    //std::string command = "cmd.exe /c " + params;
    string command = "cmd.exe /c \"(" + params + ") >nul 2>&1\"";
    system(command.c_str());
}
/*
string encryptString(string str) {
    for (char& c : str) {
        c ^= 0xAA; // Simple XOR encryption for demonstration
    }
    return str;
}

void decryptString(string& str) {
    for (char& c : str) {
        c ^= 0xAA; // Simple XOR decryption (same as encryption)
    }
}*/
