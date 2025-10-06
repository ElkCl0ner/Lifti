#include "NiftiData.hpp"

#include <fstream>
#include <iostream>
#include <limits>
#include <stdlib.h>

void* readFileIntoBuffer(const char* filepath)
{
    // Open file in binary mode and move cursor to the end
    std::ifstream file(filepath, std::ios::binary | std::ios::ate);
    if (!file)
    {
        return nullptr;
    }

    // Get file size
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    // Allocate memory
    void* buffer = malloc(size);
    if (!buffer)
    {
        return nullptr;
    }

    // Read file into buffer
    if (!file.read(static_cast<char*>(buffer), size))
    {
        free(buffer);
        return nullptr;
    }

    // Return buffer
    return buffer;
}

/**
 * @returns Whether or not the file has the opposite endianness as this machine.
 */
bool parseNiftiHeader(void* data, struct NiftiHeader& header)
{
    struct NiftiHeader* dataHeader = (struct NiftiHeader*)data;
    header = *dataHeader;

    if (header.sizeof_hdr == 348)
    {
        return false;
    }
    else if (header.sizeof_hdr == 1543569408)  // That is the representation of 348 in opposite endianness.
    {
        return true;
    }
    else
    {
        throw std::runtime_error("Could not parse invalid Nifti header.");
    }
}

/**
 * Parses and normalizes Nifti data.
 * @param data a pointer to the start of the nifti data (past the header)
 */
unsigned char* parseNiftiData(void* data, uint16_t datatype, uint16_t sizeX, uint16_t sizeY, uint16_t sizeZ)
{
    if (datatype != 4)
    {
        throw std::runtime_error("[Not Implemented] Only supporting datatype = 4 (short) at the moment.");
    }

    int16_t* interpretedData = (int16_t*)data;
    unsigned char* normalizedData = (unsigned char*)malloc(sizeX * sizeY * sizeZ * sizeof(unsigned char));

    for (uint64_t i = 0; i < sizeX * sizeY * sizeZ; i++)
    {
        normalizedData[i] = (unsigned char)interpretedData[i];
    }

    return normalizedData;
}

NiftiData::NiftiData(const char* filepath)
{
    void* filedata = readFileIntoBuffer(filepath);
    if (!filedata)
    {
        std::cerr << "[ERROR] NiftiData failed to read the file: '" << filepath << "'\n";
        return;
    }

    bool isOppositeEndian = parseNiftiHeader(filedata, this->header);
    if (isOppositeEndian)
    {
        throw std::runtime_error("[Not Implemented] This file is reverse endian.");
    }

    this->data = parseNiftiData((void*)((char*)filedata + (int)this->header.vox_offset), this->header.datatype, this->header.dim[1], this->header.dim[2], this->header.dim[3]);
}

NiftiData::~NiftiData()
{
    if (this->data)
    {
        free(this->data);
    }
}
