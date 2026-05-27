#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <vector>

// Start frame: AA FF 03 00
// End frame:   55 CC

// intra DATA is divided by 4, X,Y,Target Speed, Pixel Distance

// 24 total byte inside a frame,   24/8 = 3 targets

// struct
struct Target {
    int x;
    int y;
    int speed;
    int pixelDistance;
};

int main() {
    std::cout << std::filesystem::current_path() << std::endl;

    std::ifstream file("../radar_dump.txt");
    std::string line;

    if (!file.is_open()) {
        std::cout << "Could not open file!" << std::endl;
        return 1;
    }
    // SKRIVER BARA UT TEXT FILENS INNEHÅLL
    // while (getline(file, line)) {
    //     if (line.find("FF") != std::string::npos) {
    //         std::cout << line << std::endl;
    //     }
    // }

    // LETAR FRAME INSIDAN AV STARTBIT OCH ENDBIT

    std::string byte;

    std::vector <std::string> frame;

    std::string prev1, prev2, prev3;

    bool insideFrame;

    while (file >> byte) {                 // läser av varje div

        // Detect start frame: AA FF 03 00
        if (prev3 == "AA" &&
            prev2 == "FF" &&
            prev1 == "03" &&
            byte  == "00") {

            insideFrame = true;
            frame.clear();

            frame.push_back("AA");          // resulterar från "AA", "FF", =>  ["AA","FF"]
            frame.push_back("FF");
            frame.push_back("03");
            frame.push_back("00");
            }
        else if (insideFrame) {

            frame.push_back(byte);

            // Detect end frame: 55 CC
            if (prev1 == "55" && byte == "CC") {


                std::cout << "FRAME FOUND:\n";

                // TARGET

                std::vector<Target> targets;

                for (size_t i = 4; i + 7 < frame.size(); i += 8) {

                    Target t;

                    t.x = (std::stoi(frame[i + 1], nullptr, 16) << 8) |         // kombinerar två 8 bits till 16 bits
                           std::stoi(frame[i], nullptr, 16);

                    t.y = (std::stoi(frame[i + 3], nullptr, 16) << 8) |
                           std::stoi(frame[i + 2], nullptr, 16);

                    t.speed = (std::stoi(frame[i + 5], nullptr, 16) << 8) |
                              std::stoi(frame[i + 4], nullptr, 16);

                    t.pixelDistance = (std::stoi(frame[i + 7], nullptr, 16) << 8) |
                                       std::stoi(frame[i + 6], nullptr, 16);

                    targets.push_back(t);
                }
                int index = 0;

                for (const auto& t : targets) {
                    index++;
                    std::cout << index << " Target:"<< "\n" ;
                    std::cout << "  X=" << t.x
                              << " Y=" << t.y
                              << " Speed=" << t.speed
                              << " Dist=" << t.pixelDistance
                              << "\n";
                }
                std::cout << "\n";

                    for (const auto& b : frame) {
                        //std::cout <<"0x";          // hårdkoda
                        std::cout << b << " ";
                    }

                    std::cout << "\n\n";

                    insideFrame = false;
                }
            }
            // Shift previous bytes              // exempel byte: AA, prev3 : FF => prev 2 : FF , prev3: AA
            prev3 = prev2;
            prev2 = prev1;
            prev1 = byte;
        }

        insideFrame = false;





        // DATA DUMPS OUTSIDE OF START BIT AND END BIT

        //
        // std::string byte;
        //
        // std::string prev1 = "", prev2 = "", prev3 = "";
        //
        // bool insideFrame = false;
        //
        // while (file >> byte) {
        //
        //     // Detect START
        //     if (prev3 == "AA" &&
        //         prev2 == "FF" &&
        //         prev1 == "03" &&
        //         byte  == "00") {
        //
        //         insideFrame = true;
        //         }
        //
        //     // Detect END
        //     else if (prev1 == "55" && byte == "CC") {
        //
        //         insideFrame = false;
        //     }
        //
        //     // PRINT ONLY OUTSIDE FRAME
        //     if (!insideFrame) {
        //         std::cout << byte << " ";
        //     }
        //
        //     // shift
        //     prev3 = prev2;
        //     prev2 = prev1;
        //     prev1 = byte;
        // }


        file.close();
        return 0;
    }

