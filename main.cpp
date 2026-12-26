#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <filesystem>

int main(int argc, char** argv) {
    if (argc <= 2) return 1;

    std::filesystem::path finalFolder{ argv[1] };
    std::filesystem::path shaderFolder{ argv[2] };

    if (!std::filesystem::exists(finalFolder))
        std::filesystem::create_directory(finalFolder);

    for (auto& file : std::filesystem::directory_iterator{ shaderFolder }) {
        std::string extension{ file.path().extension().string() };
        if (extension != ".vert" && extension != ".frag" && extension != ".comp" && extension != ".slang") continue;

        std::filesystem::path spvPath{ file.path() };
        spvPath.replace_extension(".spv");
        printf("[shader-compiler] Compiling shader: %s\n", file.path().filename().string().c_str());

        char buffer[0x200];
        if (extension != ".slang")
            snprintf(buffer, sizeof(buffer), "glslang -V %s -o %s", file.path().string().c_str(), spvPath.string().c_str());
        else
            snprintf(buffer, sizeof(buffer), "slangc %s -target spirv -O3 -o %s", file.path().string().c_str(), spvPath.string().c_str());

        system(buffer);

        FILE* spvFile = fopen(spvPath.string().c_str(), "rb");
        fseek(spvFile, 0, SEEK_END);
        size_t spvFileSize = ftell(spvFile);
        fseek(spvFile, 0, SEEK_SET);
        unsigned char* spvFileData = new unsigned char[spvFileSize];
        fread(spvFileData, spvFileSize, 1, spvFile);
        fclose(spvFile);

        std::filesystem::remove(spvPath);

        std::string headerFileData{ "static unsigned char " + spvPath.stem().string() + "_shader[] {" };
        for (auto y = 0; y < spvFileSize; y++) {
            if ((y % 10) == 0)
                headerFileData += "\n\t";

            char hex[0x10];
            if (y == spvFileSize-1)
                snprintf(hex, sizeof(hex), "0x%02X", spvFileData[y]);
            else
                snprintf(hex, sizeof(hex), "0x%02X, ", spvFileData[y]);

            headerFileData += hex;
        }
        headerFileData += "\n};\n";
        delete[] spvFileData;

        std::filesystem::path headerPath{ finalFolder / spvPath.stem() };
        headerPath += ".h";
        FILE* headerFile = fopen(headerPath.string().c_str(), "wb");
        fwrite(headerFileData.data(), headerFileData.size(), 1, headerFile);
        fclose(headerFile);
    }

    printf("[shader-compiler] Successfully compiled all shader.\n");

    return 0;
}
