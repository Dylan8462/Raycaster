#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <cstdint>
#include <cstdio>
#include <vector>

constexpr int W = 320, H = 180;   // internal resolution

static const char* vsSrc = R"(#version 330 core
out vec2 uv;
void main() {
    vec2 p[3] = vec2[](vec2(-1,-1), vec2(3,-1), vec2(-1,3));
    gl_Position = vec4(p[gl_VertexID], 0, 1);
    uv = p[gl_VertexID] * 0.5 + 0.5;
    uv.y = 1.0 - uv.y;            // row 0 of the buffer is the top
})";

static const char* fsSrc = R"(#version 330 core
in vec2 uv;
out vec4 color;
uniform sampler2D tex;
void main() { color = texture(tex, uv); })";

GLuint compile(GLenum type, const char* src)
{
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[512];
        glGetShaderInfoLog(s, 512, nullptr, log);
        std::fprintf(stderr, "Shader error: %s\n", log);
    }
    return s;
}

uint32_t rgb(uint8_t r, uint8_t g, uint8_t b)
{
    return r | (g << 8) | (b << 16) | (0xFFu << 24);
}

int main()
{
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* win = glfwCreateWindow(1280, 720, "Raycaster", nullptr, nullptr);
    if (!win) { std::fprintf(stderr, "Window failed\n"); return 1; }
    glfwMakeContextCurrent(win);
    glfwSwapInterval(1);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        std::fprintf(stderr, "glad failed\n");
        return 1;
    }

    // Shader program
    GLuint prog = glCreateProgram();
    glAttachShader(prog, compile(GL_VERTEX_SHADER, vsSrc));
    glAttachShader(prog, compile(GL_FRAGMENT_SHADER, fsSrc));
    glLinkProgram(prog);

    // Core profile needs a VAO bound even with no vertex data
    GLuint vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    // Texture the pixel buffer gets uploaded into
    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, W, H, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    std::vector<uint32_t> pixels(W * H);

    while (!glfwWindowShouldClose(win))
    {
        glfwPollEvents();
        if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(win, true);

        // --- raycaster draws into `pixels` here (gradient for now) ---
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                pixels[y * W + x] = rgb(x * 255 / W, y * 255 / H, 128);

        int fbW, fbH;
        glfwGetFramebufferSize(win, &fbW, &fbH);
        glViewport(0, 0, fbW, fbH);

        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        glUseProgram(prog);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(win);
    }

    glfwTerminate();
}
