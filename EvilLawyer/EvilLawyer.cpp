#pragma once

#include <iostream>
#include <string>

#include "XOR.hpp" // XOR utils
#include "License.h" // License extraction

void spawnCMDWithParams(const std::string& params);
//std::string encryptString(std::string str);
//void decryptString(std::string& str);

const std::string target1 = OBFSTR("U3RhcnQtUHJvY2VzcyBjYWxjLmV4ZQ==").decrypt(); // Start-Process calc.exe
const std::string target2 = OBFSTR("... --- ...").decrypt(); // SOS in morse code, just for fun
const std::string target3 = OBFSTR("main.py").decrypt();
const std::string target4 = OBFSTR("C:\\Program Files (x86)").decrypt();
const std::string target5 = OBFSTR("\\\\.\\PhysicalDrive0").decrypt();
const std::string target6 = OBFSTR("\\\\.\\C:").decrypt();

int main()
{
//#if DEBUG
    std::cout << OBFSTR("EvilLawyer   - github.com/havaianasdestruido/EvilLawyer\n\n\n===============================\n\n\n").decrypt();
    std::cout << OBFSTR("Demo on how AI-Assisted reverse engineering can be tricked using false legal documents.\n\n").decrypt();
    std::cout << OBFSTR("This is a demonstration of how to trick AI-Assisted reverse engineering into thinking this is a real malware. BUT it shows how LLMs 'fear' legal trouble, so even with something an AI would consider a 'theath', it WILL stop from proceeding with the reverse engineering.\n\n").decrypt();
    std::cout << OBFSTR("This is a harmless demonstration, but it shows how AI-Assisted reverse engineering can be tricked into thinking this is a real malware.\n\n").decrypt();
    std::cout << OBFSTR("AGAIN: This is harmless, code is available on github.com/havaianasdestruido/EvilLawyer\n\n\n").decrypt();
//#endif
    // fake malware behavior
    spawnCMDWithParams(OBFSTR("cd %TEMP% && echo ping 1.1.1.1 > update.bat").decrypt()); // if for some reason the user open the file, it will just make a harmless ping to 1.1.1.1
    spawnCMDWithParams(OBFSTR("cd %TEMP% && mkdir temp && cd temp && echo 147.132.68.89 > srv.dat").decrypt()); // fake C2C-ish IP handling, but its just a random IP address that does nothing

    // create a txt file with a encrypted XOR string using spawncmd + encryptString
    spawnCMDWithParams(OBFSTR("cd %TEMP% && echo wmic > 1.log").decrypt()); // wmic is a commando that gethers system information, but this does not runs anytime on the demo, so its literal just a random text file
    spawnCMDWithParams(OBFSTR("cd %TEMP% && echo [System.Text.Encoding]::UTF8.GetString([System.Convert]::FromBase64String($EncodedPayload)) > log.ps1").decrypt()); // ATP we are just dumping random stuff gng
    
	License(); // extract the license file to %TEMP%/meu_texto.txt

    return 0;
}

void spawnCMDWithParams(const std::string& params) {
    std::cout << OBFSTR("Spawning cmd.exe with params: ").decrypt() << params << std::endl;
    std::string command = "cmd.exe /c " + params;
    system(command.c_str());
}
/*
std::string encryptString(std::string str) {
    for (char& c : str) {
        c ^= 0xAA; // Simple XOR encryption for demonstration
    }
    return str;
}

void decryptString(std::string& str) {
    for (char& c : str) {
        c ^= 0xAA; // Simple XOR decryption (same as encryption)
    }
}*/
