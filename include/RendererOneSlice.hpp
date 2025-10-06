#include <glad/glad.h>

#include "NiftiData.hpp"

enum class Axis
{
    X,
    Y,
    Z
};

class RendererOneSlice
{
    private:
        GLuint VAO;
        GLuint VBO;
        GLuint program;
        GLuint texture;

        Axis sliceAxis = Axis::X;
        float sliceIndex = 0.5f;
        unsigned int windowWidth;
        unsigned int windowHeight;

        void updateVao();

    public:
        RendererOneSlice();
        ~RendererOneSlice();
        void setNiftiData(const NiftiData& niftiData);
        void selectSliceAxis(const Axis sliceAxis);
        void selectSliceIndex(const float sliceIndex);
        void updateWindowDimensions(unsigned int width, unsigned int height);
        void onRender();
};
