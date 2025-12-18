#include "NiftiData.hpp"

#include <bit>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdlib.h>

//==============================================================
// File Access Helper Functions
//==============================================================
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

//==============================================================
// Nifti Body Parsers
//==============================================================
template <typename T>
void niftiParseBody(void* niftiBodyData, size_t numVoxels, bool normalize, unsigned char* outData)
{
    T* castedData = (T*)niftiBodyData;

    if (normalize)
    {
        T max = std::numeric_limits<T>::min();
        T min = std::numeric_limits<T>::max();

        for (size_t i = 0; i < numVoxels; i++)
        {
            max = std::max(max, castedData[i]);
            min = std::min(min, castedData[i]);
        }

        for (size_t i = 0; i < numVoxels; i++)
        {
            outData[i] = (unsigned char)((1.0f * castedData[i] + min) / (max - min) * 255.0f);
        }
    }
    else
    {
        for (size_t i = 0; i < numVoxels; i++)
        {
            outData[i] = (unsigned char)castedData[i];
        }
    }
}

//==============================================================
// NiftiData - Class Implementation
//==============================================================
NiftiData::NiftiData()
{
}

NiftiData* NiftiData::build(const std::filesystem::path& filepath)
{
    // Detect GRACE
    bool isGrace = filepath.filename().string().find(".grace.nii") != std::string::npos;
    // TODO: Consider also verifying that the data represents a valid GRACE segmentation

    // Read file
    void* filedata = nullptr;
    if (!readFileIntoBuffer(filepath.c_str(), &filedata))
    {
        std::cerr << "[ERROR] NiftiData failed to read the file: '" << filepath.c_str() << "'\n";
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
    case (int)NiftiDataType::UNSIGNED_CHAR:
        niftiParseBody<uint8_t>(niftiBodyData, numVoxels, false, normalizedData);
        break;

    case (int)NiftiDataType::SIGNED_SHORT:
        niftiParseBody<int16_t>(niftiBodyData, numVoxels, false, normalizedData);
        break;

    case (int)NiftiDataType::SIGNED_INT:
        niftiParseBody<int32_t>(niftiBodyData, numVoxels, false, normalizedData);
        break;
    
    case (int)NiftiDataType::FLOAT:
        niftiParseBody<float>(niftiBodyData, numVoxels, true, normalizedData);
        break;

    case (int)NiftiDataType::DOUBLE:
        niftiParseBody<double>(niftiBodyData, numVoxels, true, normalizedData);
        break;

    case (int)NiftiDataType::SIGNED_CHAR:
        niftiParseBody<int8_t>(niftiBodyData, numVoxels, true, normalizedData);
        break;

    case (int)NiftiDataType::UNSIGNED_SHORT:
        niftiParseBody<uint16_t>(niftiBodyData, numVoxels, true, normalizedData);
        break;

    case (int)NiftiDataType::UNSIGNED_INT:
        niftiParseBody<uint32_t>(niftiBodyData, numVoxels, true, normalizedData);
        break;

    case (int)NiftiDataType::LONG_LONG:
        niftiParseBody<int64_t>(niftiBodyData, numVoxels, true, normalizedData);
        break;

    case (int)NiftiDataType::UNSIGNED_LONG_LONG:
        niftiParseBody<uint64_t>(niftiBodyData, numVoxels, true, normalizedData);
        break;

    default:
        std::cerr << "[ERROR/Not Implemented] The datatype of this Nifti file either is not valid or has not been implemented yet...\n";
        return nullptr;
    }

    free(filedata);

    // Return NiftiData
    NiftiData* output = new NiftiData();
    output->isGraceSegmentation = isGrace;
    output->header = *header;
    output->data = normalizedData;
    return output;
}

NiftiData::~NiftiData()
{
    free(this->data);
}
