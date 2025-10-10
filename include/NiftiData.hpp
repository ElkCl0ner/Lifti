#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

enum class NiftiDataType
{
    UNKNOWN = 0,
    BOOL = 1,
    UNSIGNED_CHAR = 2,
    SIGNED_SHORT = 4,
    SIGNED_INT = 8,
    FLOAT = 16,
    COMPLEX = 32,
    DOUBLE = 64,
    RGB = 128,
    ALL = 255,
    SIGNED_CHAR = 256,
    UNSIGNED_SHORT = 512,
    UNSIGNED_INT = 768,
    LONG_LONG = 1024,
    UNSIGNED_LONG_LONG = 1280,
    LONG_DOUBLE = 1536,
    DOUBLE_PAIR = 1792,
    LONG_DOUBLE_PAIR = 2048,
    RGBA = 2304,
};

#pragma pack(push, 1)
struct NiftiHeader
{
    int32_t sizeof_hdr;
    char data_type[10];
    char db_name[18];
    int32_t extents;
    int16_t session_error;
    char regular[1];
    char dim_info[1];
    short dim[8];
    float intent_p1;
    float intent_p2;
    float intent_p3;
    int16_t intent_code;
    int16_t datatype;
    int16_t bitpix;
    int16_t slice_start;
    float pixdim[8];
    float vox_offset;
    float scl_slope;
    float scl_inter;
    int16_t slice_end;
    char slice_code;
    char xyzt_units;
    float cal_max;
    float cal_min;
    float slice_duration;
    float toffset;
    int32_t glmax;
    int32_t glmin;
    char descrip[80];
    char aux_file[24];
    int16_t qform_code;
    int16_t sform_code;
    float quatern_b;
    float quatern_c;
    float quatern_d;
    float qoffset_x;
    float qoffset_y;
    float qoffset_z;
    float srow_x[4];
    float srow_y[4];
    float srow_z[4];
    char intent_name[16];
    char magic[4];
};
#pragma pack(pop)

class NiftiData
{
    private:
        NiftiData();

    public:
        bool isGraceSegmentation;
        struct NiftiHeader header;
        unsigned char* data = nullptr;  // 3D array of greyscale voxels (each voxel is represented by 1 byte)

        ~NiftiData();
        static NiftiData* build(const std::filesystem::path& filepath);
};
