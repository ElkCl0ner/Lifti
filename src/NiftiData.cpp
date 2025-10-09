#include "NiftiData.hpp"

#include <bit>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdlib.h>

////////////////////////////////////////////////////////////////
//
//  File Access Helper Functions
//
bool readFileIntoBuffer(const char* filepath, void** outBuffer)
{
    // Open file in binary mode and move cursor to the end
    std::ifstream file(filepath, std::ios::binary | std::ios::ate);
    if (!file)
    {
        return false;
    }

    // Get file size
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    // Allocate memory
    *outBuffer = malloc(size);
    if (!*outBuffer)
    {
        return false;
    }

    // Read file into buffer
    if (!file.read(static_cast<char*>(*outBuffer), size))
    {
        free(*outBuffer);
        return false;
    }

    return true;
}

////////////////////////////////////////////////////////////////
//
//  Nifti Body Parsers
//
void niftiBodyParseSignedShort(void* niftiBodyData, size_t numVoxels, unsigned char* outData)
{
    int16_t* castedData = (int16_t*)niftiBodyData;
    for (size_t i = 0; i < numVoxels; i++)
    {
        outData[i] = (unsigned char)castedData[i];
    }
}

void niftiBodyParseFloat(void* niftiBodyData, size_t numVoxels, unsigned char* outData)
{
    float* castedData = (float*)niftiBodyData;

    float max = std::numeric_limits<float>::min();
    float min = std::numeric_limits<float>::max();
    for (size_t i = 0; i < numVoxels; i++)
    {
        max = std::max(max, castedData[i]);
        min = std::min(min, castedData[i]);
    }

    for (size_t i = 0; i < numVoxels; i++)
    {
        outData[i] = (unsigned char)((castedData[i] + min) / (max - min) * 255.0f);
    }
}

////////////////////////////////////////////////////////////////
//
//  Class NiftiData Implementation
//
NiftiData::NiftiData()
{
}

NiftiData* NiftiData::build(const std::string& filepath)
{
    void* filedata = nullptr;
    if (!readFileIntoBuffer(filepath.c_str(), &filedata))
    {
        std::cerr << "[ERROR] NiftiData failed to read the file: '" << filepath << "'\n";
        return nullptr;
    }

    // Parse header
    struct NiftiHeader* header = (struct NiftiHeader*)filedata;
    bool isOppositeEndian;
    if (header->sizeof_hdr == 348)
    {
        isOppositeEndian = false;
    }
    else if (header->sizeof_hdr == std::byteswap(348))
    {
        isOppositeEndian = true;
        std::cerr << "[Not Implemented] The Nifti file uses the opposite endianness to this machine.\n";
        return nullptr;
    }
    else
    {
        std::cerr << "[ERROR] NiftiData determined that the parsed header has the wrong format.\n";
        return nullptr;
    }

    if (header->dim[0] != 3)
    {
        std::cerr << "[ERROR] The Nifti file does not describe a 3D image.\n";
        return nullptr;
    }

    // Parse data
    void* niftiBodyData = (void*)((char*)filedata+(int)header->vox_offset);
    size_t numVoxels = header->dim[1] * header->dim[2] * header->dim[3];
    unsigned char* normalizedData = (unsigned char*)malloc(numVoxels * sizeof(unsigned char*));
    switch (header->datatype)
    {
    case (int)NiftiDataType::SIGNED_SHORT:
        niftiBodyParseSignedShort(niftiBodyData, numVoxels, normalizedData);
        break;
    
    case (int)NiftiDataType::FLOAT:
        niftiBodyParseFloat(niftiBodyData, numVoxels, normalizedData);
        break;

    default:
        std::cerr << "[ERROR/Not Implemented] The datatype of this Nifti file either is not valid or has not been implemented yet...\n";
        return nullptr;
    }

    free(filedata);

    // Return NiftiData
    NiftiData* output = new NiftiData();
    output->header = *header;
    output->data = normalizedData;
    return output;
}

NiftiData::~NiftiData()
{
    free(this->data);
}
