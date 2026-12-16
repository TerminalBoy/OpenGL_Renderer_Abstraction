#pragma once
#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>
#include <imgui.h>
#include <tuple>
#include <utility>
#include <optional>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include "../../../src/Renderer/include/Renderer.hpp"
#include <glm/gtc/type_ptr.hpp>

namespace test {

  class TestClearColor {
  public:
    static constexpr std::string_view NameString{ "Clear Color" };

  private:



  public:
    float color[3];

    TestClearColor(float red, float green, float blue)
      : color{ red, green, blue }
    {

    }

    TestClearColor(GLFWwindow* window)
      : color{ 0.5f, 0.5f, 0.5f }
    {
      std::cout << "TestClearColor constructed \n";
    }

    ~TestClearColor() {
      std::cout << "TestClearColor Destructed \n";
    }

    //void processInput() {}

    void OnOpenGLRender() {
      VALIDATE_GL_(glClearColor(color[0], color[1], color[2], 0.1f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

    }

    void OnImGuiRender() {
      ImGui::ColorEdit3("Clear Color", color);
    }



  };

  class TestMultipleTexture {
  public:
    static constexpr std::string_view NameString{ "Multiple Textures" };
  private:
    int window_width{};
    int window_height{};
    
    std::array<float, 32> Hello_Triangle_Vertices;

    std::array<int, 6> index_buffer;

    glm::mat4 proj;

    std::string VertexShaderSource;
    std::string FragmentShaderSource;

    bool VertexShaderSource_read_status;
    bool FragmentShaderSource_read_status;

    const char* v_src = VertexShaderSource.c_str();
    const char* f_src = FragmentShaderSource.c_str();

    ShaderVertex vertex_shader;
    ShaderFragment fragment_shader;

    VertexArray v_arr;
    VertexBuffer v_buff;
    ElementBuffer e_buff;

    float cameraA_x{};
    float cameraA_y{};

    float cameraB_x{};
    float cameraB_y{};

    ShaderProgram shader_program;
    Texture texture;
  public:

    TestMultipleTexture(GLFWwindow* window)
      : Hello_Triangle_Vertices{ // x,y,z,Tx,Ty,r,g,b
     -0.5f, -0.5f, 0.0f,        0.0f, 0.0f,            1.0f, 0.0f, 0.0f, // 0
      0.5f, -0.5f, 0.0f,        1.0f, 0.0f,            0.0f, 1.0f, 0.0f, // 1
      0.5f,  0.5f, 0.0f,        1.0f, 1.0f,            0.0f, 0.0f, 1.0f, // 2
     -0.5f,  0.5f, 0.0f,        0.0f, 1.0f,            0.0f, 1.0f, 0.0f // 3
      },

      index_buffer{
      0, 1, 2, 2, 3, 0
      },

      //proj(glm::ortho(-8.0f, 8.0f, -4.5f, 4.5f, -1.0f, 1.0f)),

      VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/Shaders/vertexshader.shader", VertexShaderSource)),
      FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/Shaders/fragmentshader.shader", FragmentShaderSource)),

      vertex_shader(&v_src),
      fragment_shader(&f_src),

      shader_program(vertex_shader, fragment_shader),
      texture("Assets/hellotexture.png")

    {
      std::cout << "TestMultipleTexture constructed \n";
      
      glfwGetWindowSize(window, &window_width, &window_height);

      float unit_far{ 100.f }; // how much pixels for one far(left right bottom up) unit
      proj = glm::ortho(
        (0.f - (static_cast<float>(window_width) / 2.f)) / unit_far, // left
        (0.f + (static_cast<float>(window_width) / 2.f)) / unit_far, // right

        (0.f - (static_cast<float>(window_height) / 2.f)) / unit_far, // bottom
        (0.f + (static_cast<float>(window_height) / 2.f)) / unit_far // up
      );
      //std::cout << "Vertex shader: " << VertexShaderSource << std::endl;
      //std::cout << "Fragment shader: " << FragmentShaderSource << std::endl;


      v_arr.bind();
      v_buff.bind(GL_ARRAY_BUFFER);
      v_buff.set_data(GL_ARRAY_BUFFER, Hello_Triangle_Vertices, GL_STATIC_DRAW);

      e_buff.bind();
      e_buff.set_data(GL_ELEMENT_ARRAY_BUFFER, index_buffer, GL_STATIC_DRAW);

      v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8, 0);
      v_arr.push_arrtib_pointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 8, 3 * sizeof(float));
      v_arr.push_arrtib_pointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8, 5 * sizeof(float));

      v_arr.enable(0);
      v_arr.enable(1);
      v_arr.enable(2);



      VALIDATE_GL_(glDeleteShader(vertex_shader.id()));
      VALIDATE_GL_(glDeleteShader(fragment_shader.id()));

      shader_program.Bind();

      texture.Bind();
      shader_program.SetUniform1i("u_Texture", 0);


    }

    ~TestMultipleTexture() {
      std::cout << "TestMultipleTexture Deconstructed \n";
    }

    void processInput() {}

    void OnOpenGLRender() {
      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 0.1f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      {
        shader_program.Bind();


        glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(cameraA_x * 8.f, cameraA_y * 4.5f, 0.0f));

        glm::mat4 mvp = proj * view;


        shader_program.SetUniformMat4f("u_MVP", mvp);

        v_arr.bind();

        VALIDATE_GL_(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0));
      }


      {
        shader_program.Bind();
        glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(cameraB_x * 8.f, cameraB_y * 4.5f, 0.0f));

        glm::mat4 mvp = proj * view;


        shader_program.SetUniformMat4f("u_MVP", mvp);
        v_arr.bind();

        VALIDATE_GL_(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0));

      }
    }

    void OnImGuiRender() {
      ImGui::SliderFloat("cameraA x", &cameraA_x, -1.f, 1.f);
      ImGui::SliderFloat("cameraA y", &cameraA_y, -1.f, 1.f);

      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();


      ImGui::SliderFloat("cameraB x", &cameraB_x, -1.f, 1.f);
      ImGui::SliderFloat("cameraB y", &cameraB_y, -1.f, 1.f);
    }



  };

  class TestRectangle {
  public:
    static constexpr std::string_view NameString{ "Rectangle" };
  private:
    int window_width{};
    int window_height{};

    std::array<float, 24> Hello_Triangle_Vertices = { // x,y,z,r,g,b
    -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, // 0
     0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // 1
     0.5f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f, // 2
    -0.5f,  0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // 3
    };

    std::array<unsigned int, 6> index_buffer = {
      0, 1, 2, 2, 3, 0
    };

    glm::mat4 proj;

    VertexArray v_arr;
    VertexBuffer v_buff;
    ElementBuffer e_buff;


    std::string VertexShaderSource;
    std::string FragmentShaderSource;

    bool VertexShaderSource_read_status;
    bool FragmentShaderSource_read_status;

    const char* v_src;
    const char* f_src;

    ShaderVertex vertex_shader;
    ShaderFragment fragment_shader;

    ShaderProgram shader_program;

  public:

    TestRectangle(GLFWwindow* window)
      : VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/vertexshader.shader", VertexShaderSource)),
      FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/fragmentshader.shader", FragmentShaderSource)),

      v_src(VertexShaderSource.c_str()),
      f_src(FragmentShaderSource.c_str()),

      vertex_shader(&v_src),
      fragment_shader(&f_src),

      shader_program(vertex_shader, fragment_shader)

    {
      std::cout << "TestRectangle constructed \n";
      //std::cout << "Vertex shader: " << VertexShaderSource << std::endl;
      //std::cout << "Fragment shader: " << FragmentShaderSource << std::endl;

      glfwGetWindowSize(window, &window_width, &window_height);

      float unit_far{ 100.f }; // how much pixels for one far(left right bottom up) unit
      proj = glm::ortho(
        (0.f - (static_cast<float>(window_width) / 2.f)) / unit_far, // left
        (0.f + (static_cast<float>(window_width) / 2.f)) / unit_far, // right

        (0.f - (static_cast<float>(window_height) / 2.f)) / unit_far, // bottom
        (0.f + (static_cast<float>(window_height) / 2.f)) / unit_far // up
      );

      proj = glm::scale(proj, glm::vec3(3.f, 3.f, 3.f));
      v_arr.bind();

      v_buff.bind(GL_ARRAY_BUFFER);
      v_buff.set_data(GL_ARRAY_BUFFER, Hello_Triangle_Vertices, GL_STATIC_DRAW);

      e_buff.bind();
      e_buff.set_data(GL_ELEMENT_ARRAY_BUFFER, index_buffer, GL_STATIC_DRAW);

      v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);
      v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 3 * sizeof(float));

      v_arr.enable(0);
      v_arr.enable(1);

      VALIDATE_GL_(glDeleteShader(vertex_shader.id()));
      VALIDATE_GL_(glDeleteShader(fragment_shader.id()));

    }

    ~TestRectangle() {
      std::cout << "TestRectangle Destructed \n";
    }

    void processInput() {}

    void OnOpenGLRender() {

      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 0.1f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));


      shader_program.Bind();;
      v_arr.bind();
      shader_program.SetUniformMat4f("u_MVP", proj);
      VALIDATE_GL_(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0));


    }

    void OnImGuiRender() {}


  };

  class TestTriangle {
  public:
    static constexpr std::string_view NameString{ "Triangle" };

  private:

    int window_width{};
    int window_height{};

    std::array<float, 18> Hello_Triangle_Vertices = { // x,y,z,r,g,b
     0.0f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f, // 0
     0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // 1
    -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f  // 2
    };

    std::array<unsigned int, 3> index_buffer = {
      0, 1, 2
    };

    glm::mat4 proj;

    VertexArray v_arr;
    VertexBuffer v_buff;
    ElementBuffer e_buff;


    std::string VertexShaderSource;
    std::string FragmentShaderSource;

    bool VertexShaderSource_read_status;
    bool FragmentShaderSource_read_status;

    const char* v_src;
    const char* f_src;

    ShaderVertex vertex_shader;
    ShaderFragment fragment_shader;

    ShaderProgram shader_program;

  public:

    TestTriangle(GLFWwindow* window)
      : VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/vertexshader.shader", VertexShaderSource)),
      FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/fragmentshader.shader", FragmentShaderSource)),

      v_src(VertexShaderSource.c_str()),
      f_src(FragmentShaderSource.c_str()),

      vertex_shader(&v_src),
      fragment_shader(&f_src),

      shader_program(vertex_shader, fragment_shader)

    {

      //std::cout << "Vertex shader: " << VertexShaderSource << std::endl;
      //std::cout << "Fragment shader: " << FragmentShaderSource << std::endl;
      std::cout << "TestTriangle constructed \n";

      glfwGetWindowSize(window, &window_width, &window_height);

      float unit_far{ 100.f }; // how much pixels for one far(left right bottom up) unit
      proj = glm::ortho(
        (0.f - (static_cast<float>(window_width) / 2.f)) / unit_far, // left
        (0.f + (static_cast<float>(window_width) / 2.f)) / unit_far, // right

        (0.f - (static_cast<float>(window_height) / 2.f)) / unit_far, // bottom
        (0.f + (static_cast<float>(window_height) / 2.f)) / unit_far // up
      );

      proj = glm::scale(proj, glm::vec3(3.f, 3.f, 3.f));

      v_arr.bind();

      v_buff.bind(GL_ARRAY_BUFFER);
      v_buff.set_data(GL_ARRAY_BUFFER, Hello_Triangle_Vertices, GL_STATIC_DRAW);

      e_buff.bind();
      e_buff.set_data(GL_ELEMENT_ARRAY_BUFFER, index_buffer, GL_STATIC_DRAW);

      v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);
      v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 3 * sizeof(float));

      v_arr.enable(0);
      v_arr.enable(1);

      VALIDATE_GL_(glDeleteShader(vertex_shader.id()));
      VALIDATE_GL_(glDeleteShader(fragment_shader.id()));

    }

    ~TestTriangle() {
      std::cout << "TestTriangle Destructed \n";
    }

    void processInput() {}

    void OnOpenGLRender() {

      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 0.1f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
      shader_program.Bind();;
      v_arr.bind();
      shader_program.SetUniformMat4f("u_MVP", proj);
      VALIDATE_GL_(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0));


    }

    void OnImGuiRender() {}


  };


  class Test3DCube {
  public:
    static constexpr std::string_view NameString{ "3D Cube" };
  private:
    int window_width{};
    int window_height{};
    
    std::array<float, 180> Hello_Triangle_Vertices

    {

      -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
      0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
      -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, -0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f



    };

    std::array<int, 6> index_buffer;

    glm::mat4 proj;

    std::string VertexShaderSource;
    std::string FragmentShaderSource;

    bool VertexShaderSource_read_status;
    bool FragmentShaderSource_read_status;

    const char* v_src = VertexShaderSource.c_str();
    const char* f_src = FragmentShaderSource.c_str();

    ShaderVertex vertex_shader;
    ShaderFragment fragment_shader;

    VertexArray v_arr;
    VertexBuffer v_buff;
    ElementBuffer e_buff;

    float cameraA_x{};
    float cameraA_y{};

    float cameraB_x{};
    float cameraB_y{};

    ShaderProgram shader_program;
    Texture texture;
  public:

    Test3DCube(GLFWwindow* window)
      :

      index_buffer{
      0, 1, 2, 2, 3, 0
      },


      VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/Shaders/vertexshader.shader", VertexShaderSource)),
      FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/Shaders/fragmentshader.shader", FragmentShaderSource)),

      vertex_shader(&v_src),
      fragment_shader(&f_src),

      shader_program(vertex_shader, fragment_shader),
      texture("Assets/hellotexture.png")

    {
      //std::cout << "TestMultipleTexture constructed \n";
      std::cout << NameString << " Constructed \n";
      
      glfwGetWindowSize(window, &window_width, &window_height);
      proj = glm::perspective(glm::radians(45.0f), static_cast<float>(window_width) / static_cast<float>(window_height), 0.1f, 100.0f);

      //std::cout << "Vertex shader: " << VertexShaderSource << std::endl;
      //std::cout << "Fragment shader: " << FragmentShaderSource << std::endl;


      v_arr.bind();
      v_buff.bind(GL_ARRAY_BUFFER);
      v_buff.set_data(GL_ARRAY_BUFFER, Hello_Triangle_Vertices, GL_STATIC_DRAW);

      //e_buff.bind();
      //e_buff.set_data(GL_ELEMENT_ARRAY_BUFFER, index_buffer, GL_STATIC_DRAW);

      v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, 0);
      v_arr.push_arrtib_pointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, 3 * sizeof(float));
      v_arr.push_arrtib_pointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, 5 * sizeof(float));

      v_arr.enable(0);
      v_arr.enable(1);
      //v_arr.enable(2);



      VALIDATE_GL_(glDeleteShader(vertex_shader.id()));
      VALIDATE_GL_(glDeleteShader(fragment_shader.id()));

      shader_program.Bind();

      texture.Bind();
      shader_program.SetUniform1i("u_Texture", 0);

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));

    }

    ~Test3DCube() {
      std::cout << NameString << " Deconstructed \n";
    }

    //void processInput() {}

    void OnOpenGLRender() {
      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 0.1f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
      


      {
        shader_program.Bind();

        glm::mat4 model = glm::mat4(1.0f);
        // model = glm::rotate(model, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));

        model = glm::rotate(model, static_cast<float>(glfwGetTime()) * glm::radians(50.0f),
          glm::vec3(0.5f, 1.0f, 0.0f));

        glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -3.0f));

        glm::mat4 mvp = proj * view * model;


        shader_program.SetUniformMat4f("u_MVP", mvp);

        v_arr.bind();

        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }
    }

    void OnImGuiRender() {

    }



  };




  class TestMultiple3DCube {
  public:
    static constexpr std::string_view NameString{ "Multiple 3D Cube" };
  private:
    int window_width{};
    int window_height{};

    std::array<float, 180> Hello_Triangle_Vertices

    {

      -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
      0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
      -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, -0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f



    };
    // translations
    glm::vec3 cubePositions[10] = {
      glm::vec3(0.0f, 0.0f, 0.0f),
      glm::vec3(2.0f, 5.0f, -15.0f),
      glm::vec3(-1.5f, -2.2f, -2.5f),
      glm::vec3(-3.8f, -2.0f, -12.3f),
      glm::vec3(2.4f, -0.4f, -3.5f),
      glm::vec3(-1.7f, 3.0f, -7.5f),
      glm::vec3(1.3f, -2.0f, -2.5f),
      glm::vec3(1.5f, 2.0f, -2.5f),
      glm::vec3(1.5f, 0.2f, -1.5f),
      glm::vec3(-1.3f, 1.0f, -1.5f)
    };

    std::array<int, 6> index_buffer;

    glm::mat4 proj;

    std::string VertexShaderSource;
    std::string FragmentShaderSource;

    bool VertexShaderSource_read_status;
    bool FragmentShaderSource_read_status;

    const char* v_src = VertexShaderSource.c_str();
    const char* f_src = FragmentShaderSource.c_str();

    ShaderVertex vertex_shader;
    ShaderFragment fragment_shader;

    VertexArray v_arr;
    VertexBuffer v_buff;
    ElementBuffer e_buff;

    ShaderProgram shader_program;
    Texture texture;

    glm::vec3 cameraPos = glm::vec3(0, 0, 0);
    glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 cameraDirection = glm::normalize(cameraPos - cameraTarget);

    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 cameraRight = glm::normalize(glm::cross(up, cameraDirection));

    glm::vec3 cameraUp = glm::cross(cameraDirection, cameraRight);


  public:

    TestMultiple3DCube(GLFWwindow* window)
      :

      index_buffer{
      0, 1, 2, 2, 3, 0
      },


      VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/Shaders/vertexshader.shader", VertexShaderSource)),
      FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/Shaders/fragmentshader.shader", FragmentShaderSource)),

      vertex_shader(&v_src),
      fragment_shader(&f_src),

      shader_program(vertex_shader, fragment_shader),
      texture("Assets/hellotexture.png")

    {
      //std::cout << "TestMultipleTexture constructed \n";
      std::cout << NameString << " Constructed \n";

      glfwGetWindowSize(window, &window_width, &window_height);
      proj = glm::perspective(glm::radians(45.0f), static_cast<float>(window_width) / static_cast<float>(window_height), 0.1f, 100.0f);

      //std::cout << "Vertex shader: " << VertexShaderSource << std::endl;
      //std::cout << "Fragment shader: " << FragmentShaderSource << std::endl;


      v_arr.bind();
      v_buff.bind(GL_ARRAY_BUFFER);
      v_buff.set_data(GL_ARRAY_BUFFER, Hello_Triangle_Vertices, GL_STATIC_DRAW);

      //e_buff.bind();
      //e_buff.set_data(GL_ELEMENT_ARRAY_BUFFER, index_buffer, GL_STATIC_DRAW);

      v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, 0);
      v_arr.push_arrtib_pointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, 3 * sizeof(float));
      v_arr.push_arrtib_pointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, 5 * sizeof(float));

      v_arr.enable(0);
      v_arr.enable(1);
      //v_arr.enable(2);



      VALIDATE_GL_(glDeleteShader(vertex_shader.id()));
      VALIDATE_GL_(glDeleteShader(fragment_shader.id()));

      shader_program.Bind();

      texture.Bind();
      shader_program.SetUniform1i("u_Texture", 0);

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));

    }

    ~TestMultiple3DCube() {
      std::cout << NameString << " Deconstructed \n";
    }

    void processInput() {}

    void OnOpenGLRender() {
      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 0.1f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));



      shader_program.Bind();

      v_arr.bind();

      for (unsigned int i = 0; i < 10; i++)
      {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, cubePositions[i]);

        float angle = 20.0f * i;

        model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
        //model = glm::rotate(model, static_cast<float>(glfwGetTime()) * glm::radians(50.f), glm::vec3(0.5f, 1.0f, 0.8f));

        //glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -3.0f));
        const float radius = 20.0f;
        float camX = sin(glfwGetTime()) * radius;
        float camZ = cos(glfwGetTime()) * radius;
        glm::mat4 view;
        view = glm::lookAt(glm::vec3(camX, 0.0, camZ), glm::vec3(0.0, 0.0, 0.0),
          glm::vec3(0.0, 1.0, 0.0));

        glm::mat4 mvp = proj * view * model;


        shader_program.SetUniformMat4f("u_MVP", mvp);

        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }


      VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));

    }

    void OnImGuiRender() {

    }



  };






  class TestWalkAround_Multiple3DCube {
  public:
    static constexpr std::string_view NameString{ "Walk Around Multiple 3D Cube" };
  private:

    GLFWwindow* glfw_window = nullptr;
    Camera camera;
    int window_width{};
    int window_height{};

    std::array<float, 180> Hello_Triangle_Vertices

    {

      -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
      0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
      -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, -0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
      0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
      -0.5f, 0.5f, 0.5f, 0.0f, 0.0f,
      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f



    };
    // translations
    glm::vec3 cubePositions[10] = {
      glm::vec3(0.0f, 0.0f, 0.0f),
      glm::vec3(2.0f, 5.0f, -15.0f),
      glm::vec3(-1.5f, -2.2f, -2.5f),
      glm::vec3(-3.8f, -2.0f, -12.3f),
      glm::vec3(2.4f, -0.4f, -3.5f),
      glm::vec3(-1.7f, 3.0f, -7.5f),
      glm::vec3(1.3f, -2.0f, -2.5f),
      glm::vec3(1.5f, 2.0f, -2.5f),
      glm::vec3(1.5f, 0.2f, -1.5f),
      glm::vec3(-1.3f, 1.0f, -1.5f)
    };

    std::array<int, 6> index_buffer;

    glm::mat4 proj;

    std::string VertexShaderSource;
    std::string FragmentShaderSource;

    bool VertexShaderSource_read_status;
    bool FragmentShaderSource_read_status;

    const char* v_src = VertexShaderSource.c_str();
    const char* f_src = FragmentShaderSource.c_str();

    ShaderVertex vertex_shader;
    ShaderFragment fragment_shader;

    VertexArray v_arr;
    VertexBuffer v_buff;
    ElementBuffer e_buff;

    
    ShaderProgram shader_program;
    Texture texture;

    glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
    glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    float deltaTime{};
    float lastFrame{};

  public:

    TestWalkAround_Multiple3DCube(GLFWwindow* window)
      :
      glfw_window(window),
      camera(window),

      index_buffer{
      0, 1, 2, 2, 3, 0
      },

      

      VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/Shaders/vertexshader.shader", VertexShaderSource)),
      FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/Shaders/fragmentshader.shader", FragmentShaderSource)),

      vertex_shader(&v_src),
      fragment_shader(&f_src),

      shader_program(vertex_shader, fragment_shader),
      texture("Assets/hellotexture.png")

    {
      //std::cout << "TestMultipleTexture constructed \n";
      std::cout << NameString << " Constructed \n";


      glfwGetWindowSize(window, &window_width, &window_height);
      proj = glm::perspective(glm::radians(45.0f), static_cast<float>(window_width) / static_cast<float>(window_height), 0.1f, 100.0f);

      //std::cout << "Vertex shader: " << VertexShaderSource << std::endl;
      //std::cout << "Fragment shader: " << FragmentShaderSource << std::endl;
      //SetCameraMode(glfw_window, true);

      camera.SetCameraEnabled();
      camera.SetCursorInvisible();
      camera.SetMouseSharedWithImGui();
      camera.SetKeyboardSharedWithImGui();


      v_arr.bind();
      v_buff.bind(GL_ARRAY_BUFFER);
      v_buff.set_data(GL_ARRAY_BUFFER, Hello_Triangle_Vertices, GL_STATIC_DRAW);

      //e_buff.bind();
      //e_buff.set_data(GL_ELEMENT_ARRAY_BUFFER, index_buffer, GL_STATIC_DRAW);

      v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, 0);
      v_arr.push_arrtib_pointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, 3 * sizeof(float));
      v_arr.push_arrtib_pointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, 5 * sizeof(float));

      v_arr.enable(0);
      v_arr.enable(1);
      //v_arr.enable(2);



      VALIDATE_GL_(glDeleteShader(vertex_shader.id()));
      VALIDATE_GL_(glDeleteShader(fragment_shader.id()));

      shader_program.Bind();

      texture.Bind();
      shader_program.SetUniform1i("u_Texture", 0);

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
    }

    ~TestWalkAround_Multiple3DCube() {
      // SetCameraMode(glfw_window, false);
      camera.SetCameraDisabled();
      camera.SetCursorVisible();
      std::cout << NameString << " Deconstructed \n";
    }

    void processInput() {
      camera.predefined_generic_WASD_control();
      camera.CameraDisablingKey_control();
    }

    void OnOpenGLRender() {
      camera.OnOpenGLRender();

      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 0.1f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));



      shader_program.Bind();

      v_arr.bind();

      for (unsigned int i = 0; i < 10; i++)
      {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, cubePositions[i]);

        float angle = 20.0f * i;

        model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
        //model = glm::rotate(model, static_cast<float>(glfwGetTime()) * glm::radians(50.f), glm::vec3(0.5f, 1.0f, 0.8f));

        //glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -3.0f));
        
        glm::mat4 view;
        view = camera.GetViewMatrix();;

        glm::mat4 mvp = proj * view * model;


        shader_program.SetUniformMat4f("u_MVP", mvp);

        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }


      //VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));

    }

    void OnImGuiRender() {
      ImGui::Text("Use WASD keys to move the camera...");
      ImGui::Text("Use SPACE and LCTRL keys to move the camera Up or Down...");
      ImGui::Text("Move mouse to rotate camera");
      ImGui::Spacing();
      ImGui::Text("Press ESC to disable camera and enable mouse");
    }

    


  };

  class TestLightingAmbient{
    Camera camera;
    int window_width{};
    int window_height{};

    public:
    static constexpr std::string_view NameString{ "Lighting Ambient" };
    std::array<float, 6*3*6> Vertices{
    // front
    -0.5f,  0.5f, 0.5f,
    -0.5f, -0.5f, 0.5f,
     0.5f,  0.5f, 0.5f,
 
     0.5f,  0.5f, 0.5f,
    -0.5f, -0.5f, 0.5f,
     0.5f, -0.5f, 0.5f,
 
    // back

    -0.5f,  0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,
     0.5f,  0.5f, -0.5f,
 
     0.5f,  0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,
     0.5f, -0.5f, -0.5f,

 
    // left

    -0.5f,  0.5f,  0.5f,
    -0.5f,  0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,

    -0.5f,  0.5f,  0.5f,
    -0.5f, -0.5f, -0.5f,
    -0.5f, -0.5f,  0.5f,


    //right

     0.5f,  0.5f,  0.5f,
     0.5f,  0.5f, -0.5f,
     0.5f, -0.5f, -0.5f,

     0.5f,  0.5f,  0.5f,
     0.5f, -0.5f, -0.5f,
     0.5f, -0.5f,  0.5f,
 
 
    //up

     -0.5f, 0.5f,  0.5f,
      0.5f, 0.5f, -0.5f,
     -0.5f, 0.5f, -0.5f,
 
     -0.5f, 0.5f,  0.5f,
      0.5f, 0.5f,  0.5f,
      0.5f, 0.5f, -0.5f,


    //down 


     -0.5f, -0.5f,  0.5f,
      0.5f, -0.5f, -0.5f,
     -0.5f, -0.5f, -0.5f,
 
     -0.5f, -0.5f,  0.5f,
      0.5f, -0.5f,  0.5f,
      0.5f, -0.5f, -0.5f,


    };
    glm::mat4 proj;
    glm::mat4 model_cube = glm::mat4(1);
    glm::mat4 model_light = glm::mat4(1);
    glm::vec3 cube_color = glm::vec3(1.f, 1.f, 1.f);
    glm::vec3 light_color = glm::vec3(1.f, 1.f, 1.f);

    glm::vec3 light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string VertexShaderSource;
    std::string FragmentShaderSource;

    bool VertexShaderSource_read_status;
    bool FragmentShaderSource_read_status;

    const char* v_src = VertexShaderSource.c_str();
    const char* f_src = FragmentShaderSource.c_str();

    ShaderVertex vertex_shader;
    ShaderFragment fragment_shader;
    ShaderProgram shader_program;

    VertexArray v_arr;
    VertexBuffer v_buff;
    public:

    TestLightingAmbient(GLFWwindow* window)
    : 
      
      camera(window),
      VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLightingAmbient/vertexshader.shader", VertexShaderSource)),
      FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLightingAmbient/fragmentshader.shader", FragmentShaderSource)),

      vertex_shader(&v_src),
      fragment_shader(&f_src),

      shader_program(vertex_shader, fragment_shader)
    {
      std::cout << NameString << " Constructed \n";
      
      glfwGetWindowSize(window, &window_width, &window_height);
      proj = glm::perspective(glm::radians(45.0f), static_cast<float>(window_width) / static_cast<float>(window_height), 0.1f, 100.0f);

      if (!VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      v_arr.bind();
      v_buff.bind(GL_ARRAY_BUFFER);
      v_buff.set_data(GL_ARRAY_BUFFER, Vertices, GL_STATIC_DRAW);

      v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, 0);

      v_arr.enable(0);
      shader_program.Bind();

      camera.SetCameraEnabled();
      camera.SetDragStyleCamera();
      camera.SetMouseSharedWithImGui();
      camera.SetKeyboardSharedWithImGui();



      model_light = glm::translate(model_light, light_source_translation);
      model_light = glm::scale(model_light, glm::vec3(0.5f, 0.5f, 0.5f));
      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
    }

    void OnOpenGLRender(){
      camera.OnOpenGLRender();

      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = camera.GetViewMatrix();

      { // cube
        shader_program.Bind();
        v_arr.bind();

        glm::mat4 mvp = proj * view * model_cube;
        shader_program.SetUniform1i("rendering_light_source", 0);
        shader_program.SetUniformMat4f("u_MVP", mvp);
        shader_program.SetUniformVec3f("object_color", glm::vec3(1.0f, 0.5f, 0.5f));
        shader_program.SetUniformVec3f("light_color", light_color);


        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }


      { // light
        shader_program.Bind();
        v_arr.bind();
        
        
        glm::mat4 mvp = proj * view * model_light;

        shader_program.SetUniform1i("rendering_light_source", 1);
        shader_program.SetUniformMat4f("u_MVP", mvp);
        shader_program.SetUniformVec3f("light_color", glm::vec3(1.0f, 1.0f, 1.0f));

        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }
      
    }

    void processInput(){
      camera.predefined_generic_WASD_control();
    }
    

    ~TestLightingAmbient(){
      std::cout << NameString << " Deconstructed" << std::endl;
      camera.SetCameraDisabled();
    }

    void OnImGuiRender() {
      ImGui::Text("Use WASD keys to move the camera...");
      ImGui::Text("Use SPACE and LCTRL keys to move the camera Up or Down...");
      ImGui::Text("Move mouse to rotate camera");
      ImGui::Spacing();
      ImGui::Text("Press ESC to disable camera and enable mouse");
    }
  };


  class TestLightingDiffuse{
    Camera camera;
    int window_width{};
    int window_height{};

    public:
    static constexpr std::string_view NameString{ "Lighting Diffuse" };
    std::array<float, 6*6*6> Vertices{ // xyz, normals
    // front
    -0.5f,  0.5f, 0.5f,  0.f, 0.f, 1.f,
    -0.5f, -0.5f, 0.5f,  0.f, 0.f, 1.f,
     0.5f,  0.5f, 0.5f,  0.f, 0.f, 1.f,
 
     0.5f,  0.5f, 0.5f,  0.f, 0.f, 1.f,
    -0.5f, -0.5f, 0.5f,  0.f, 0.f, 1.f,
     0.5f, -0.5f, 0.5f,  0.f, 0.f, 1.f,
 
    // back

    -0.5f,  0.5f, -0.5f,  0.f, 0.f, -1.f,
    -0.5f, -0.5f, -0.5f,  0.f, 0.f, -1.f,
     0.5f,  0.5f, -0.5f,  0.f, 0.f, -1.f,
 
     0.5f,  0.5f, -0.5f,  0.f, 0.f, -1.f,
    -0.5f, -0.5f, -0.5f,  0.f, 0.f, -1.f,
     0.5f, -0.5f, -0.5f,  0.f, 0.f, -1.f,

 
    // left

    -0.5f,  0.5f,  0.5f,  -1.f, 0.f, 0.f,
    -0.5f,  0.5f, -0.5f,  -1.f, 0.f, 0.f,
    -0.5f, -0.5f, -0.5f,  -1.f, 0.f, 0.f,

    -0.5f,  0.5f,  0.5f,  -1.f, 0.f, 0.f,
    -0.5f, -0.5f, -0.5f,  -1.f, 0.f, 0.f,
    -0.5f, -0.5f,  0.5f,  -1.f, 0.f, 0.f,


    //right

     0.5f,  0.5f,  0.5f,  1.f, 0.f, 0.f,
     0.5f,  0.5f, -0.5f,  1.f, 0.f, 0.f,
     0.5f, -0.5f, -0.5f,  1.f, 0.f, 0.f,

     0.5f,  0.5f,  0.5f,  1.f, 0.f, 0.f,
     0.5f, -0.5f, -0.5f,  1.f, 0.f, 0.f,
     0.5f, -0.5f,  0.5f,  1.f, 0.f, 0.f,
 
 
    //up

     -0.5f, 0.5f,  0.5f,  0.f, 1.f, 0.f,
      0.5f, 0.5f, -0.5f,  0.f, 1.f, 0.f,
     -0.5f, 0.5f, -0.5f,  0.f, 1.f, 0.f,
 
     -0.5f, 0.5f,  0.5f,  0.f, 1.f, 0.f,
      0.5f, 0.5f,  0.5f,  0.f, 1.f, 0.f,
      0.5f, 0.5f, -0.5f,  0.f, 1.f, 0.f,


    //down 


     -0.5f, -0.5f,  0.5f,  0.f, -1.f, 0.f,
      0.5f, -0.5f, -0.5f,  0.f, -1.f, 0.f,
     -0.5f, -0.5f, -0.5f,  0.f, -1.f, 0.f,
 
     -0.5f, -0.5f,  0.5f,  0.f, -1.f, 0.f,
      0.5f, -0.5f,  0.5f,  0.f, -1.f, 0.f,
      0.5f, -0.5f, -0.5f,  0.f, -1.f, 0.f,


    };
    glm::mat4 proj;
    glm::mat4 model_cube = glm::mat4(1);
    glm::mat4 model_light = glm::mat4(1);
    glm::vec3 cube_color = glm::vec3(0.2f, 0.8f, 0.2f); // green-ish
    //glm::vec3 light_color = glm::vec3(1.f, 0.3f, 0.3f); // red-ish
    glm::vec3 light_color = glm::vec3(1.f, 1.0f, 1.0f); 

    glm::vec3 light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string VertexShaderSource;
    std::string FragmentShaderSource;

    bool VertexShaderSource_read_status;
    bool FragmentShaderSource_read_status;

    const char* v_src = VertexShaderSource.c_str();
    const char* f_src = FragmentShaderSource.c_str();

    ShaderVertex vertex_shader;
    ShaderFragment fragment_shader;
    ShaderProgram shader_program;

    VertexArray v_arr;
    VertexBuffer v_buff;
    public:

    TestLightingDiffuse(GLFWwindow* window)
    : 
      
      camera(window),
      VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLightingDiffuse/vertexshader.shader", VertexShaderSource)),
      FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLightingDiffuse/fragmentshader.shader", FragmentShaderSource)),

      vertex_shader(&v_src),
      fragment_shader(&f_src),

      shader_program(vertex_shader, fragment_shader)
    {
      std::cout << NameString << " Constructed \n";
      
      glfwGetWindowSize(window, &window_width, &window_height);
      proj = glm::perspective(glm::radians(45.0f), static_cast<float>(window_width) / static_cast<float>(window_height), 0.1f, 100.0f);

      if (!VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      v_arr.bind();
      v_buff.bind(GL_ARRAY_BUFFER);
      v_buff.set_data(GL_ARRAY_BUFFER, Vertices, GL_STATIC_DRAW);
      

      v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);
      v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 3 * sizeof(float));


      v_arr.enable(0);
      v_arr.enable(1);

      shader_program.Bind();

      camera.SetCameraEnabled();
      camera.SetDragStyleCamera();
      camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      // allow proper keyboard and mouse sharing with imgui
      camera.SetMouseSharedWithImGui();
      camera.SetKeyboardSharedWithImGui();


      model_light = glm::translate(model_light, light_source_translation);
      model_light = glm::scale(model_light, glm::vec3(0.5f, 0.5f, 0.5f));

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
    }

    void OnOpenGLRender(){
      camera.OnOpenGLRender();

      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = camera.GetViewMatrix();

      { // cube
        shader_program.Bind();
        v_arr.bind();

        glm::mat4 mvp = proj * view * model_cube;
        shader_program.SetUniform1i("rendering_light_source", 0);

        shader_program.SetUniformMat4f("projection", proj);
        shader_program.SetUniformMat4f("view", view);
        shader_program.SetUniformMat4f("model", model_cube);

        shader_program.SetUniformVec3f("object_color", cube_color);
        shader_program.SetUniformVec3f("light_color", light_color);
        shader_program.SetUniformVec3f("lightPos", light_source_translation);

        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }


      { // light
        shader_program.Bind();
        v_arr.bind();
        
        
        glm::mat4 mvp = proj * view * model_light;

        shader_program.SetUniform1i("rendering_light_source", 1);
        
        shader_program.SetUniformMat4f("projection", proj);
        shader_program.SetUniformMat4f("view", view);
        shader_program.SetUniformMat4f("model", model_light);
        shader_program.SetUniformVec3f("lightPos", light_source_translation);


        shader_program.SetUniformVec3f("light_color", light_color);

        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }
      
    }

    void processInput(){
      camera.predefined_generic_WASD_control();
    }
    

    ~TestLightingDiffuse(){
      std::cout << NameString << " Deconstructed" << std::endl;
      camera.SetCameraDisabled();
    }

    void OnImGuiRender() {
      ImGui::Text("Use WASD keys to move the camera...");
      ImGui::Text("Use SPACE and LCTRL keys to move the camera Up or Down...");
      ImGui::Text("Move mouse to rotate camera");
      ImGui::Spacing();
      ImGui::Text("Press ESC to disable camera and enable mouse");
      ImGui::Spacing();
      ImGui::ColorEdit3("Light Color : ", glm::value_ptr(light_color));
      ImGui::Spacing();
      ImGui::ColorEdit3("Cube Color : ", glm::value_ptr(cube_color));


    }
  };



  class TestLightingSpecular{
    Camera camera;
    int window_width{};
    int window_height{};

    public:
    static constexpr std::string_view NameString{ "Lighting Specular" };
    std::array<float, 6*6*6> Vertices{ // xyz, normals
    // front
    -0.5f,  0.5f, 0.5f,  0.f, 0.f, 1.f,
    -0.5f, -0.5f, 0.5f,  0.f, 0.f, 1.f,
     0.5f,  0.5f, 0.5f,  0.f, 0.f, 1.f,
 
     0.5f,  0.5f, 0.5f,  0.f, 0.f, 1.f,
    -0.5f, -0.5f, 0.5f,  0.f, 0.f, 1.f,
     0.5f, -0.5f, 0.5f,  0.f, 0.f, 1.f,
 
    // back

    -0.5f,  0.5f, -0.5f,  0.f, 0.f, -1.f,
    -0.5f, -0.5f, -0.5f,  0.f, 0.f, -1.f,
     0.5f,  0.5f, -0.5f,  0.f, 0.f, -1.f,
 
     0.5f,  0.5f, -0.5f,  0.f, 0.f, -1.f,
    -0.5f, -0.5f, -0.5f,  0.f, 0.f, -1.f,
     0.5f, -0.5f, -0.5f,  0.f, 0.f, -1.f,

 
    // left

    -0.5f,  0.5f,  0.5f,  -1.f, 0.f, 0.f,
    -0.5f,  0.5f, -0.5f,  -1.f, 0.f, 0.f,
    -0.5f, -0.5f, -0.5f,  -1.f, 0.f, 0.f,

    -0.5f,  0.5f,  0.5f,  -1.f, 0.f, 0.f,
    -0.5f, -0.5f, -0.5f,  -1.f, 0.f, 0.f,
    -0.5f, -0.5f,  0.5f,  -1.f, 0.f, 0.f,


    //right

     0.5f,  0.5f,  0.5f,  1.f, 0.f, 0.f,
     0.5f,  0.5f, -0.5f,  1.f, 0.f, 0.f,
     0.5f, -0.5f, -0.5f,  1.f, 0.f, 0.f,

     0.5f,  0.5f,  0.5f,  1.f, 0.f, 0.f,
     0.5f, -0.5f, -0.5f,  1.f, 0.f, 0.f,
     0.5f, -0.5f,  0.5f,  1.f, 0.f, 0.f,
 
 
    //up

     -0.5f, 0.5f,  0.5f,  0.f, 1.f, 0.f,
      0.5f, 0.5f, -0.5f,  0.f, 1.f, 0.f,
     -0.5f, 0.5f, -0.5f,  0.f, 1.f, 0.f,
 
     -0.5f, 0.5f,  0.5f,  0.f, 1.f, 0.f,
      0.5f, 0.5f,  0.5f,  0.f, 1.f, 0.f,
      0.5f, 0.5f, -0.5f,  0.f, 1.f, 0.f,


    //down 


     -0.5f, -0.5f,  0.5f,  0.f, -1.f, 0.f,
      0.5f, -0.5f, -0.5f,  0.f, -1.f, 0.f,
     -0.5f, -0.5f, -0.5f,  0.f, -1.f, 0.f,
 
     -0.5f, -0.5f,  0.5f,  0.f, -1.f, 0.f,
      0.5f, -0.5f,  0.5f,  0.f, -1.f, 0.f,
      0.5f, -0.5f, -0.5f,  0.f, -1.f, 0.f,


    };
    glm::mat4 proj;
    glm::mat4 model_cube = glm::mat4(1);
    glm::mat4 model_light = glm::mat4(1);
    glm::vec3 cube_color = glm::vec3(0.2f, 0.8f, 0.2f); // green-ish
    //glm::vec3 light_color = glm::vec3(1.f, 0.3f, 0.3f); // red-ish
    glm::vec3 light_color = glm::vec3(1.f, 1.0f, 1.0f); 

    glm::vec3 light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string VertexShaderSource;
    std::string FragmentShaderSource;

    bool VertexShaderSource_read_status;
    bool FragmentShaderSource_read_status;

    const char* v_src = VertexShaderSource.c_str();
    const char* f_src = FragmentShaderSource.c_str();

    ShaderVertex vertex_shader;
    ShaderFragment fragment_shader;
    ShaderProgram shader_program;

    VertexArray v_arr;
    VertexBuffer v_buff;
    public:

    TestLightingSpecular(GLFWwindow* window)
    : 
      
      camera(window),
      VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLightingSpecular/vertexshader.shader", VertexShaderSource)),
      FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLightingSpecular/fragmentshader.shader", FragmentShaderSource)),

      vertex_shader(&v_src),
      fragment_shader(&f_src),

      shader_program(vertex_shader, fragment_shader)
    {
      std::cout << NameString << " Constructed \n";
      
      glfwGetWindowSize(window, &window_width, &window_height);
      proj = glm::perspective(glm::radians(45.0f), static_cast<float>(window_width) / static_cast<float>(window_height), 0.1f, 100.0f);

      if (!VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      v_arr.bind();
      v_buff.bind(GL_ARRAY_BUFFER);
      v_buff.set_data(GL_ARRAY_BUFFER, Vertices, GL_STATIC_DRAW);
      

      v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);
      v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 3 * sizeof(float));


      v_arr.enable(0);
      v_arr.enable(1);

      shader_program.Bind();

      camera.SetCameraEnabled();
      camera.SetDragStyleCamera();
      camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      // allow proper keyboard and mouse sharing with imgui
      camera.SetMouseSharedWithImGui();
      camera.SetKeyboardSharedWithImGui();


      model_light = glm::translate(model_light, light_source_translation);
      model_light = glm::scale(model_light, glm::vec3(0.5f, 0.5f, 0.5f));
      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
    }

    void OnOpenGLRender(){
      camera.OnOpenGLRender();

      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = camera.GetViewMatrix();

      { // cube
        shader_program.Bind();
        v_arr.bind();

        glm::mat4 mvp = proj * view * model_cube;
        shader_program.SetUniform1i("rendering_light_source", 0);

        shader_program.SetUniformMat4f("projection", proj);
        shader_program.SetUniformMat4f("view", view);
        shader_program.SetUniformMat4f("model", model_cube);

        shader_program.SetUniformVec3f("object_color", cube_color);
        shader_program.SetUniformVec3f("light_color", light_color);
        shader_program.SetUniformVec3f("lightPos", light_source_translation);
        shader_program.SetUniformVec3f("viewPos", camera.GetPosition());

        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }


      { // light
        shader_program.Bind();
        v_arr.bind();
        
        
        glm::mat4 mvp = proj * view * model_light;

        shader_program.SetUniform1i("rendering_light_source", 1);
        
        shader_program.SetUniformMat4f("projection", proj);
        shader_program.SetUniformMat4f("view", view);
        shader_program.SetUniformMat4f("model", model_light);
        shader_program.SetUniformVec3f("lightPos", light_source_translation);


        shader_program.SetUniformVec3f("light_color", light_color);

        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }
      
    }

    void processInput(){
      camera.predefined_generic_WASD_control();
    }
    

    ~TestLightingSpecular(){
      std::cout << NameString << " Deconstructed" << std::endl;
      camera.SetCameraDisabled();
    }

    void OnImGuiRender() {
      ImGui::Text("Use WASD keys to move the camera...");
      ImGui::Text("Use SPACE and LCTRL keys to move the camera Up or Down...");
      ImGui::Text("Move mouse to rotate camera");
      ImGui::Spacing();
      ImGui::Text("Press ESC to disable camera and enable mouse");
      ImGui::Spacing();
      ImGui::ColorEdit3("Light Color : ", glm::value_ptr(light_color));
      ImGui::Spacing();
      ImGui::ColorEdit3("Cube Color : ", glm::value_ptr(cube_color));


    }
  };

  class TestLighting_Materials{
    Camera camera;
    int window_width{};
    int window_height{};


    struct Material {
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      glm::vec3 pos;
      glm::vec3 color;
      glm::mat4 mat_model;
      float specular_power;
      enum class Type {
        Emerald, Pearl, Bronze, Gold, Cyan_Plastic, 
        Red_Plastic, Green_Rubber, Yellow_Rubber, None
      };
      Material() : mat_model(0.f){}
      Material(Type type)
      : ambient(0.f), diffuse(1.f), specular(0.f), mat_model(1.f), pos(0.f)
      {
        switch (type){

          case Type::Emerald:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.f, 1.f, 0.f); // color of the object;
          break;

          case Type::Pearl:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 2.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::Bronze:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.7); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.722f, 0.337f, 0.145f); // color of the object;
          break;

          case Type::Gold:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.9); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9804f, 0.8824f, 0.0078f); // color of the object;
          break;

          case Type::Cyan_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.8f, 0.8f); // color of the object;
          break;

          case Type::Red_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 256.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.0f, 0.0f); // color of the object;
          break;

          case Type::Green_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Yellow_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::None:
            mat_model = glm::mat4(0.f);
          break;
        }  
      }
    };
    Material::Type Current_Material;
    struct Light{
      glm::vec3 color;
      glm::mat4 mat_model;
      glm::vec3 scale;
      glm::vec3 pos;
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      Light()
      : 
      color(1.0f, 1.0f, 1.0f), 
      mat_model(1), 
      scale(0.5f, 0.5f, 0.5f),
      ambient(1.f), diffuse(1.f), specular(1.f)
      {

      }
    };
    

    public:
    static constexpr std::string_view NameString{ "Lighting Meterials" };
    std::array<float, 6*6*6> Vertices{ // xyz, normals
    // front
    -0.5f,  0.5f, 0.5f,  0.f, 0.f, 1.f,
    -0.5f, -0.5f, 0.5f,  0.f, 0.f, 1.f,
     0.5f,  0.5f, 0.5f,  0.f, 0.f, 1.f,
 
     0.5f,  0.5f, 0.5f,  0.f, 0.f, 1.f,
    -0.5f, -0.5f, 0.5f,  0.f, 0.f, 1.f,
     0.5f, -0.5f, 0.5f,  0.f, 0.f, 1.f,
 
    // back

    -0.5f,  0.5f, -0.5f,  0.f, 0.f, -1.f,
    -0.5f, -0.5f, -0.5f,  0.f, 0.f, -1.f,
     0.5f,  0.5f, -0.5f,  0.f, 0.f, -1.f,
 
     0.5f,  0.5f, -0.5f,  0.f, 0.f, -1.f,
    -0.5f, -0.5f, -0.5f,  0.f, 0.f, -1.f,
     0.5f, -0.5f, -0.5f,  0.f, 0.f, -1.f,

 
    // left

    -0.5f,  0.5f,  0.5f,  -1.f, 0.f, 0.f,
    -0.5f,  0.5f, -0.5f,  -1.f, 0.f, 0.f,
    -0.5f, -0.5f, -0.5f,  -1.f, 0.f, 0.f,

    -0.5f,  0.5f,  0.5f,  -1.f, 0.f, 0.f,
    -0.5f, -0.5f, -0.5f,  -1.f, 0.f, 0.f,
    -0.5f, -0.5f,  0.5f,  -1.f, 0.f, 0.f,


    //right

     0.5f,  0.5f,  0.5f,  1.f, 0.f, 0.f,
     0.5f,  0.5f, -0.5f,  1.f, 0.f, 0.f,
     0.5f, -0.5f, -0.5f,  1.f, 0.f, 0.f,

     0.5f,  0.5f,  0.5f,  1.f, 0.f, 0.f,
     0.5f, -0.5f, -0.5f,  1.f, 0.f, 0.f,
     0.5f, -0.5f,  0.5f,  1.f, 0.f, 0.f,
 
 
    //up

     -0.5f, 0.5f,  0.5f,  0.f, 1.f, 0.f,
      0.5f, 0.5f, -0.5f,  0.f, 1.f, 0.f,
     -0.5f, 0.5f, -0.5f,  0.f, 1.f, 0.f,
 
     -0.5f, 0.5f,  0.5f,  0.f, 1.f, 0.f,
      0.5f, 0.5f,  0.5f,  0.f, 1.f, 0.f,
      0.5f, 0.5f, -0.5f,  0.f, 1.f, 0.f,


    //down 


     -0.5f, -0.5f,  0.5f,  0.f, -1.f, 0.f,
      0.5f, -0.5f, -0.5f,  0.f, -1.f, 0.f,
     -0.5f, -0.5f, -0.5f,  0.f, -1.f, 0.f,
 
     -0.5f, -0.5f,  0.5f,  0.f, -1.f, 0.f,
      0.5f, -0.5f,  0.5f,  0.f, -1.f, 0.f,
      0.5f, -0.5f, -0.5f,  0.f, -1.f, 0.f,


    };
    glm::mat4 proj;
    
    Material cube;
    Light light;

    glm::vec3 light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string VertexShaderSource;
    std::string FragmentShaderSource;

    bool VertexShaderSource_read_status;
    bool FragmentShaderSource_read_status;

    const char* v_src = VertexShaderSource.c_str();
    const char* f_src = FragmentShaderSource.c_str();

    ShaderVertex vertex_shader;
    ShaderFragment fragment_shader;
    ShaderProgram shader_program;

    VertexArray v_arr;
    VertexBuffer v_buff;
    public:

    TestLighting_Materials(GLFWwindow* window)
    : 
      
      camera(window),
      VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_Materials/vertexshader.shader", VertexShaderSource)),
      FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_Materials/fragmentshader.shader", FragmentShaderSource)),

      vertex_shader(&v_src),
      fragment_shader(&f_src),

      shader_program(vertex_shader, fragment_shader)
    {
      std::cout << NameString << " Constructed \n";
      
      camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      camera.pitch = 12.9f; 
      camera.yaw = 50.83f; 

      glfwGetWindowSize(window, &window_width, &window_height);
      proj = glm::perspective(glm::radians(45.0f), static_cast<float>(window_width) / static_cast<float>(window_height), 0.1f, 100.0f);

      if (!VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      light.pos = light_source_translation;
      light.mat_model = glm::translate(light.mat_model, light.pos);
      light.mat_model = glm::scale(light.mat_model, light.scale);

      Current_Material = Material::Type::None;

      v_arr.bind();
      v_buff.bind(GL_ARRAY_BUFFER);
      v_buff.set_data(GL_ARRAY_BUFFER, Vertices, GL_STATIC_DRAW);
      

      v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);
      v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 3 * sizeof(float));


      v_arr.enable(0);
      v_arr.enable(1);

      shader_program.Bind();

      camera.SetCameraEnabled();
      camera.SetDragStyleCamera();
      camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      // allow proper keyboard and mouse sharing with imgui
      camera.SetMouseSharedWithImGui();
      camera.SetKeyboardSharedWithImGui();
      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));

    }

    void OnOpenGLRender(){
      camera.OnOpenGLRender();

      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = camera.GetViewMatrix();

      { // cube
        shader_program.Bind();
        v_arr.bind();

        glm::mat4 mvp = proj * view * cube.mat_model;
        shader_program.SetUniform1i("rendering_light_source", 0);

        shader_program.SetUniformMat4f("projection", proj);
        shader_program.SetUniformMat4f("view", view);
        shader_program.SetUniformMat4f("model", cube.mat_model);

        shader_program.SetUniformVec3f("material.color", cube.color);
        shader_program.SetUniformVec3f("light.color", light.color);
        shader_program.SetUniformVec3f("light.pos", light.pos);
        shader_program.SetUniformVec3f("camera.pos", camera.GetPosition());

        shader_program.SetUniformVec3f("material.ambient", cube.ambient);
        shader_program.SetUniformVec3f("material.diffuse", cube.diffuse);
        shader_program.SetUniformVec3f("material.specular", cube.specular);
        shader_program.SetUniform1f("material.specular_power", cube.specular_power);


        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }


      { // light
        shader_program.Bind();
        v_arr.bind();
        

        shader_program.SetUniform1i("rendering_light_source", 1);
        
        shader_program.SetUniformMat4f("projection", proj);
        shader_program.SetUniformMat4f("view", view);
        shader_program.SetUniformMat4f("model", light.mat_model);
        
        shader_program.SetUniformVec3f("light.color", light.color);
        shader_program.SetUniformVec3f("light.ambient", light.ambient);
        shader_program.SetUniformVec3f("light.diffuse", light.diffuse);
        shader_program.SetUniformVec3f("light.specular", light.specular);


        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, 36));
      }
      
    }

    void processInput(){
      camera.predefined_generic_WASD_control();
    }
    

    ~TestLighting_Materials(){
      std::cout << NameString << " Deconstructed" << std::endl;
      camera.SetCameraDisabled();
    }

    void OnImGuiRender() {
      ImGui::Text("Use WASD keys to move the camera...");
      ImGui::Text("Use SPACE and LCTRL keys to move the camera Up or Down...");
      ImGui::Text("Move mouse to rotate camera");
      ImGui::Spacing();
      ImGui::Text("Press ESC to disable camera and enable mouse");
      ImGui::Spacing();
      ImGui::ColorEdit3("Light Color : ", glm::value_ptr(light.color));
      ImGui::Spacing();
      ImGui::ColorEdit3("Cube Color : ", glm::value_ptr(cube.color));

      //temp 
      ImGui::Text("Camera Pos: (%.2f, %.2f, %.2f)", camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
      ImGui::Text("Pitch: %.2f", camera.pitch);
      ImGui::Text("Yaw: %.2f", camera.yaw);
      ImGui::Spacing();
      ImGui::Text("Select desired Material:");
      
      if (Current_Material == Material::Type::None){
        if (ImGui::Button("Emerald")) {
          Current_Material = Material::Type::Emerald;
          cube = Material(Material::Type::Emerald);
        }
        if (ImGui::Button("Pearl")) {
          Current_Material = Material::Type::Pearl;
          cube = Material(Material::Type::Pearl);
        }
        if (ImGui::Button("Bronze")) {
          Current_Material = Material::Type::Bronze;
          cube = Material(Material::Type::Bronze);
        }
        if (ImGui::Button("Gold")) {
          Current_Material = Material::Type::Gold;
          cube = Material(Material::Type::Gold);
        }
        if (ImGui::Button("Cyan Plastic")) {
          Current_Material = Material::Type::Cyan_Plastic;
          cube = Material(Material::Type::Cyan_Plastic);
        }
        if (ImGui::Button("Red Plastic")) {
          Current_Material = Material::Type::Red_Plastic;
          cube = Material(Material::Type::Red_Plastic);
        }
        if (ImGui::Button("Green Rubber")) {
          Current_Material = Material::Type::Green_Rubber;
          cube = Material(Material::Type::Green_Rubber);
        }
        if (ImGui::Button("Yellow Rubber")) {
          Current_Material = Material::Type::Yellow_Rubber;
          cube = Material(Material::Type::Yellow_Rubber);
        }
        
      } else {
        if (ImGui::Button("<--- Select another Material")) { 
          Current_Material = Material::Type::None;
          cube = Material(Material::Type::None);
        }
      }


    }

    
  };

  class TestLighting_DiffuseMap {
    int m_window_width{};
    int m_window_height{};
    Camera m_camera;
    std::array<float, 6*6*(6+2)> m_Vertices{ //xyz, normals, Texture_xy
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
     
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 0.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
     -0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
    
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,     -1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,     -1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      1.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
    
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       1.0f, 1.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f

    };
    
    struct Light{
      glm::vec3 color;
      glm::mat4 mat_model;
      glm::vec3 scale;
      glm::vec3 pos;
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      Light()
      : 
      color(1.0f, 1.0f, 1.0f), 
      mat_model(1), 
      scale(0.5f, 0.5f, 0.5f),
      ambient(1.f), diffuse(1.f), specular(1.f)
      {

      }
    };

    struct Material {
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      glm::vec3 pos;
      glm::vec3 color;
      glm::mat4 mat_model;
      float specular_power;
      enum class Type {
        Emerald, Pearl, Bronze, Gold, Cyan_Plastic, 
        Red_Plastic, Green_Rubber, Yellow_Rubber, Neutral, None
      };
      Material() : mat_model(0.f){}
      Material(Type type)
      : ambient(0.f), diffuse(1.f), specular(0.f), mat_model(1.f), pos(0.f)
      {
        switch (type){

          case Type::Emerald:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.f, 1.f, 0.f); // color of the object;
          break;

          case Type::Pearl:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 2.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::Bronze:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.7); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.722f, 0.337f, 0.145f); // color of the object;
          break;

          case Type::Gold:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.9); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9804f, 0.8824f, 0.0078f); // color of the object;
          break;

          case Type::Cyan_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.8f, 0.8f); // color of the object;
          break;

          case Type::Red_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 256.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.0f, 0.0f); // color of the object;
          break;

          case Type::Green_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Yellow_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Neutral:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::None:
            mat_model = glm::mat4(0.f);
          break;
        }  
      }
    };

    glm::mat4 m_proj;
    Material m_cube;
    Light m_light;

    glm::vec3 m_light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string m_VertexShaderSource;
    std::string m_FragmentShaderSource;

    bool m_VertexShaderSource_read_status;
    bool m_FragmentShaderSource_read_status;

    const char* m_v_src = m_VertexShaderSource.c_str();
    const char* m_f_src = m_FragmentShaderSource.c_str();

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
    ShaderProgram m_shader_program;

    VertexArray m_v_arr;
    VertexBuffer m_v_buff;
    Texture m_diffuse_map;
    public:
    static constexpr std::string_view NameString{"Diffuse Map"};
    
    TestLighting_DiffuseMap(GLFWwindow* window)
    : m_camera(window),
      
      m_VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_DiffuseMap/vertexshader.shader", m_VertexShaderSource)),
      m_FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_DiffuseMap/fragmentshader.shader", m_FragmentShaderSource)),
      
      m_vertex_shader(&m_v_src), 
      m_fragment_shader(&m_f_src),

      m_shader_program(m_vertex_shader, m_fragment_shader),
      m_diffuse_map("Assets/Wooden_Box_Steel_Frame.png")

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);


      m_cube = Material(Material::Type::Neutral);
      m_light.pos = m_light_source_translation;
      m_light.scale = glm::vec3(0.5f);
      m_light.mat_model = glm::translate(m_light.mat_model, m_light.pos);
      m_light.mat_model = glm::scale(m_light.mat_model, m_light.scale);



      if (!m_VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!m_FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      m_v_arr.bind();
      m_v_buff.bind(GL_ARRAY_BUFFER);
      m_v_buff.set_data(GL_ARRAY_BUFFER, m_Vertices, GL_STATIC_DRAW);

      m_v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 0);
      m_v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 3 * sizeof(float));
      m_v_arr.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 6 * sizeof(float));

      m_v_arr.enable(0);
      m_v_arr.enable(1);
      m_v_arr.enable(2);
      
      m_shader_program.Bind();
      m_diffuse_map.Bind();
      
      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      m_camera.pitch = 12.9f; 
      m_camera.yaw = 50.83f; 

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));

    }

    ~TestLighting_DiffuseMap(){
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      m_camera.OnOpenGLRender();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = m_camera.GetViewMatrix();

      { //cube 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 0);
        m_shader_program.SetUniform1i("rendering_specular", 0);
        
        m_shader_program.SetUniformMat4f("model", m_cube.mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        m_shader_program.SetUniformVec3f("material.color", m_cube.color);
        m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

        m_shader_program.SetUniformVec3f("light.color", m_light.color);
        m_shader_program.SetUniformVec3f("light.pos", m_light.pos);
        m_shader_program.SetUniformVec3f("light.ambient", m_light.ambient);
        m_shader_program.SetUniformVec3f("light.diffuse", m_light.diffuse);
        m_shader_program.SetUniformVec3f("light.specular", m_light.specular);


        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

        m_shader_program.SetUniform1i("material.diffuse", 0);
        
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      { // light 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 1);
        m_shader_program.SetUniformMat4f("model", m_light.mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        //m_shader_program.SetUniformVec3f("material.color", m_cube.color);
        //m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

        m_shader_program.SetUniformVec3f("light.color", m_light.color);
        m_shader_program.SetUniformVec3f("light.pos", m_light.pos);

        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
        
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      




    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
    }

    void OnImGuiRender(){}

    
  };

  class TestLighting_SpecularMap {
    int m_window_width{};
    int m_window_height{};
    Camera m_camera;
    std::array<float, 6*6*(6+2)> m_Vertices{ //xyz, normals, Texture_xy
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
     
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 0.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
     -0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
    
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,     -1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,     -1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      1.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
    
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       1.0f, 1.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f

    };
    
    struct Light{
      glm::vec3 color;
      glm::mat4 mat_model;
      glm::vec3 scale;
      glm::vec3 pos;
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      Light()
      : 
      color(1.0f, 1.0f, 1.0f), 
      mat_model(1), 
      scale(0.5f, 0.5f, 0.5f),
      ambient(0.3f), diffuse(1.f), specular(1.f)
      {

      }
    };

    struct Material {
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      glm::vec3 pos;
      glm::vec3 color;
      glm::mat4 mat_model;
      float specular_power;
      enum class Type {
        Emerald, Pearl, Bronze, Gold, Cyan_Plastic, 
        Red_Plastic, Green_Rubber, Yellow_Rubber, Neutral, None
      };
      Material() : mat_model(0.f){}
      Material(Type type)
      : ambient(0.f), diffuse(1.f), specular(0.f), mat_model(1.f), pos(0.f)
      {
        switch (type){

          case Type::Emerald:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.f, 1.f, 0.f); // color of the object;
          break;

          case Type::Pearl:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 2.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::Bronze:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.7); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.722f, 0.337f, 0.145f); // color of the object;
          break;

          case Type::Gold:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.9); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9804f, 0.8824f, 0.0078f); // color of the object;
          break;

          case Type::Cyan_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.8f, 0.8f); // color of the object;
          break;

          case Type::Red_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 256.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.0f, 0.0f); // color of the object;
          break;

          case Type::Green_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Yellow_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Neutral:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::None:
            mat_model = glm::mat4(0.f);
          break;
        }  
      }
    };

    glm::mat4 m_proj;
    Material m_cube;
    Light m_light;

    glm::vec3 m_light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string m_VertexShaderSource;
    std::string m_FragmentShaderSource;

    bool m_VertexShaderSource_read_status;
    bool m_FragmentShaderSource_read_status;

    const char* m_v_src = m_VertexShaderSource.c_str();
    const char* m_f_src = m_FragmentShaderSource.c_str();

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
    ShaderProgram m_shader_program;

    VertexArray m_v_arr;
    VertexBuffer m_v_buff;
    Texture m_diffuse_map;
    Texture m_specular_map;
    public:
    static constexpr std::string_view NameString{"Specular Map"};
    
    TestLighting_SpecularMap(GLFWwindow* window)
    : m_camera(window),
      
      m_VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_SpecularMap/vertexshader.shader", m_VertexShaderSource)),
      m_FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_SpecularMap/fragmentshader.shader", m_FragmentShaderSource)),
      
      m_vertex_shader(&m_v_src), 
      m_fragment_shader(&m_f_src),

      m_shader_program(m_vertex_shader, m_fragment_shader),
      m_specular_map("Assets/Steel_Frame.png"),
      m_diffuse_map("Assets/Wooden_Box_Steel_Frame.png")

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);


      m_cube = Material(Material::Type::Neutral);
      m_light.pos = m_light_source_translation;
      m_light.scale = glm::vec3(0.5f);
      m_light.mat_model = glm::translate(m_light.mat_model, m_light.pos);
      m_light.mat_model = glm::scale(m_light.mat_model, m_light.scale);



      if (!m_VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!m_FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      m_v_arr.bind();
      m_v_buff.bind(GL_ARRAY_BUFFER);
      m_v_buff.set_data(GL_ARRAY_BUFFER, m_Vertices, GL_STATIC_DRAW);

      m_v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 0);
      m_v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 3 * sizeof(float));
      m_v_arr.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 6 * sizeof(float));

      m_v_arr.enable(0);
      m_v_arr.enable(1);
      m_v_arr.enable(2);
      
      m_shader_program.Bind();
      m_diffuse_map.Bind(0);
      m_specular_map.Bind(1);
      
      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      m_camera.pitch = 12.9f; 
      m_camera.yaw = 50.83f; 

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));

    }

    ~TestLighting_SpecularMap(){
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      m_camera.OnOpenGLRender();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = m_camera.GetViewMatrix();

      { //cube 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 0);
        m_shader_program.SetUniform1i("rendering_specular", 1);
        
        m_shader_program.SetUniformMat4f("model", m_cube.mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        m_shader_program.SetUniformVec3f("material.color", m_cube.color);
        m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

        m_shader_program.SetUniformVec3f("light.color", m_light.color);
        m_shader_program.SetUniformVec3f("light.pos", m_light.pos);
        m_shader_program.SetUniformVec3f("light.ambient", m_light.ambient);
        m_shader_program.SetUniformVec3f("light.diffuse", m_light.diffuse);
        m_shader_program.SetUniformVec3f("light.specular", m_light.specular);


        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

        m_shader_program.SetUniform1i("material.diffuse", 0);
        m_shader_program.SetUniform1i("material.specular", 1);

        
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      { // light 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 1);
        m_shader_program.SetUniformMat4f("model", m_light.mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        //m_shader_program.SetUniformVec3f("material.color", m_cube.color);
        //m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

        m_shader_program.SetUniformVec3f("light.color", m_light.color);
        m_shader_program.SetUniformVec3f("light.pos", m_light.pos);

        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
        
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      




    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
    }

    void OnImGuiRender(){}

    
  };


  class TestLighting_DirectionalLight {
    int m_window_width{};
    int m_window_height{};
    Camera m_camera;
    std::array<float, 6*6*(6+2)> m_Vertices{ //xyz, normals, Texture_xy
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
     
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 0.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
     -0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
    
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,     -1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,     -1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      1.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
    
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       1.0f, 1.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f

    };
    
    struct Light{
      glm::vec3 color;
      glm::mat4 mat_model;
      glm::vec3 scale;
      glm::vec3 pos;
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      Light()
      : 
      color(1.0f, 1.0f, 1.0f), 
      mat_model(1), 
      scale(0.5f, 0.5f, 0.5f),
      ambient(0.3f), diffuse(1.f), specular(1.f)
      {

      }
    };

    struct Material {
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      glm::vec3 pos;
      glm::vec3 color;
      glm::mat4 mat_model;
      float specular_power;
      enum class Type {
        Emerald, Pearl, Bronze, Gold, Cyan_Plastic, 
        Red_Plastic, Green_Rubber, Yellow_Rubber, Neutral, None
      };
      Material() : mat_model(0.f){}
      Material(Type type)
      : ambient(0.f), diffuse(1.f), specular(0.f), mat_model(1.f), pos(0.f)
      {
        switch (type){

          case Type::Emerald:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.f, 1.f, 0.f); // color of the object;
          break;

          case Type::Pearl:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 2.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::Bronze:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.7); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.722f, 0.337f, 0.145f); // color of the object;
          break;

          case Type::Gold:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.9); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9804f, 0.8824f, 0.0078f); // color of the object;
          break;

          case Type::Cyan_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.8f, 0.8f); // color of the object;
          break;

          case Type::Red_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 256.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.0f, 0.0f); // color of the object;
          break;

          case Type::Green_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Yellow_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Neutral:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::None:
            mat_model = glm::mat4(0.f);
          break;
        }  
      }
    };

    glm::vec3 cubePositions[10] = { // translations
      glm::vec3(0.0f, 0.0f, 0.0f),
      glm::vec3(2.0f, 5.0f, -15.0f),
      glm::vec3(-1.5f, -2.2f, -2.5f),
      glm::vec3(-3.8f, -2.0f, -12.3f),
      glm::vec3(2.4f, -0.4f, -3.5f),
      glm::vec3(-1.7f, 3.0f, -7.5f),
      glm::vec3(1.3f, -2.0f, -2.5f),
      glm::vec3(1.5f, 2.0f, -2.5f),
      glm::vec3(1.5f, 0.2f, -1.5f),
      glm::vec3(-1.3f, 1.0f, -1.5f)
    };

    glm::mat4 m_proj;
    std::vector<Material> m_cubes;
    Light m_light;

    glm::vec3 m_light_source_translation = glm::vec3(2.f, 4.f, -5.f) * glm::vec3(5.f);
    std::string m_VertexShaderSource;
    std::string m_FragmentShaderSource;

    bool m_VertexShaderSource_read_status;
    bool m_FragmentShaderSource_read_status;

    const char* m_v_src = m_VertexShaderSource.c_str();
    const char* m_f_src = m_FragmentShaderSource.c_str();

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
    ShaderProgram m_shader_program;

    VertexArray m_v_arr;
    VertexBuffer m_v_buff;
    Texture m_diffuse_map;
    Texture m_specular_map;
    public:
    static constexpr std::string_view NameString{"Directional Lights"};
    
    TestLighting_DirectionalLight(GLFWwindow* window)
    : m_camera(window),
      
      m_VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_DirectionalLight/vertexshader.shader", m_VertexShaderSource)),
      m_FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_DirectionalLight/fragmentshader.shader", m_FragmentShaderSource)),
      
      m_vertex_shader(&m_v_src), 
      m_fragment_shader(&m_f_src),

      m_shader_program(m_vertex_shader, m_fragment_shader),
      m_specular_map("Assets/Steel_Frame.png"),
      m_diffuse_map("Assets/Wooden_Box_Steel_Frame.png"),
      m_cubes(10)

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);


      //m_cube = Material(Material::Type::Neutral);
      
      for (std::size_t i{}; i < m_cubes.size(); ++i){
        m_cubes[i] = Material(Material::Type::Neutral);
        m_cubes[i].pos =  cubePositions[i];
        m_cubes[i].mat_model = glm::translate(m_cubes[i].mat_model, m_cubes[i].pos);
      }
      
      m_light.pos = m_light_source_translation;
      m_light.scale = glm::vec3(0.5f);
      m_light.mat_model = glm::translate(m_light.mat_model, m_light.pos);
      m_light.mat_model = glm::scale(m_light.mat_model, m_light.scale);



      if (!m_VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!m_FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      m_v_arr.bind();
      m_v_buff.bind(GL_ARRAY_BUFFER);
      m_v_buff.set_data(GL_ARRAY_BUFFER, m_Vertices, GL_STATIC_DRAW);

      m_v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 0);
      m_v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 3 * sizeof(float));
      m_v_arr.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 6 * sizeof(float));

      m_v_arr.enable(0);
      m_v_arr.enable(1);
      m_v_arr.enable(2);
      
      m_shader_program.Bind();
      m_diffuse_map.Bind(0);
      m_specular_map.Bind(1);
      
      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      m_camera.pitch = 12.9f; 
      m_camera.yaw = 50.83f; 

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));

    }

    ~TestLighting_DirectionalLight(){
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      m_camera.OnOpenGLRender();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = m_camera.GetViewMatrix();

      for (std::size_t i{}; i < m_cubes.size(); ++i)
      { //cube 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 0);
        m_shader_program.SetUniform1i("rendering_specular", 1);
        
        m_shader_program.SetUniformMat4f("model", m_cubes[i].mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        m_shader_program.SetUniformVec3f("material.color", m_cubes[i].color);
        m_shader_program.SetUniform1f("material.specular_power", m_cubes[i].specular_power);

        m_shader_program.SetUniformVec3f("light.color", m_light.color);
        m_shader_program.SetUniformVec3f("light.pos", m_light.pos);
        m_shader_program.SetUniformVec3f("light.ambient", m_light.ambient);
        m_shader_program.SetUniformVec3f("light.diffuse", m_light.diffuse);
        m_shader_program.SetUniformVec3f("light.specular", m_light.specular);


        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

        m_shader_program.SetUniform1i("material.diffuse", 0);
        m_shader_program.SetUniform1i("material.specular", 1);

        
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      { // light 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 1);
        m_shader_program.SetUniformMat4f("model", m_light.mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        //m_shader_program.SetUniformVec3f("material.color", m_cube.color);
        //m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

        m_shader_program.SetUniformVec3f("light.color", m_light.color);
        m_shader_program.SetUniformVec3f("light.pos", m_light.pos);

        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
        
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      




    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
    }

    void OnImGuiRender(){}

    
  };



  class TestLighting_Attenuation {
    int m_window_width{};
    int m_window_height{};
    Camera m_camera;
    std::array<float, 6*6*(6+2)> m_Vertices{ //xyz, normals, Texture_xy
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
     
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 0.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
     -0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
    
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,     -1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,     -1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      1.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
    
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       1.0f, 1.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f

    };
    
    struct Light{
      glm::vec3 color;
      glm::mat4 mat_model;
      glm::vec3 scale;
      glm::vec3 pos;
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      Light()
      : 
      color(1.0f, 1.0f, 1.0f), 
      mat_model(1), 
      scale(0.5f, 0.5f, 0.5f),
      ambient(0.3f), diffuse(1.f), specular(1.f)
      {

      }
    };

    struct Material {
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      glm::vec3 pos;
      glm::vec3 color;
      glm::mat4 mat_model;
      float specular_power;
      enum class Type {
        Emerald, Pearl, Bronze, Gold, Cyan_Plastic, 
        Red_Plastic, Green_Rubber, Yellow_Rubber, Neutral, None
      };
      Material() : mat_model(0.f){}
      Material(Type type)
      : ambient(0.f), diffuse(1.f), specular(0.f), mat_model(1.f), pos(0.f)
      {
        switch (type){

          case Type::Emerald:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.f, 1.f, 0.f); // color of the object;
          break;

          case Type::Pearl:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 2.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::Bronze:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.7); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.722f, 0.337f, 0.145f); // color of the object;
          break;

          case Type::Gold:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.9); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9804f, 0.8824f, 0.0078f); // color of the object;
          break;

          case Type::Cyan_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.8f, 0.8f); // color of the object;
          break;

          case Type::Red_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 256.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.0f, 0.0f); // color of the object;
          break;

          case Type::Green_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Yellow_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Neutral:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::None:
            mat_model = glm::mat4(0.f);
          break;
        }  
      }
    };

    glm::vec3 cubePositions[10] = { // translations
      glm::vec3(0.0f, 0.0f, 0.0f),
      glm::vec3(2.0f, 5.0f, -15.0f),
      glm::vec3(-1.5f, -2.2f, -2.5f),
      glm::vec3(-3.8f, -2.0f, -12.3f),
      glm::vec3(2.4f, -0.4f, -3.5f),
      glm::vec3(-1.7f, 3.0f, -7.5f),
      glm::vec3(1.3f, -2.0f, -2.5f),
      glm::vec3(1.5f, 2.0f, -2.5f),
      glm::vec3(1.5f, 0.2f, -1.5f),
      glm::vec3(-1.3f, 1.0f, -1.5f)
    };

    glm::mat4 m_proj;
    std::vector<Material> m_cubes;
    Light m_light;

    glm::vec3 m_light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string m_VertexShaderSource;
    std::string m_FragmentShaderSource;

    bool m_VertexShaderSource_read_status;
    bool m_FragmentShaderSource_read_status;

    const char* m_v_src = m_VertexShaderSource.c_str();
    const char* m_f_src = m_FragmentShaderSource.c_str();

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
    ShaderProgram m_shader_program;

    VertexArray m_v_arr;
    VertexBuffer m_v_buff;
    Texture m_diffuse_map;
    Texture m_specular_map;
    public:
    static constexpr std::string_view NameString{"Attenuation Point Light"};
    
    TestLighting_Attenuation(GLFWwindow* window)
    : m_camera(window),
      
      m_VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_Attenuation/vertexshader.shader", m_VertexShaderSource)),
      m_FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_Attenuation/fragmentshader.shader", m_FragmentShaderSource)),
      
      m_vertex_shader(&m_v_src), 
      m_fragment_shader(&m_f_src),

      m_shader_program(m_vertex_shader, m_fragment_shader),
      m_specular_map("Assets/Steel_Frame.png"),
      m_diffuse_map("Assets/Wooden_Box_Steel_Frame.png"),
      m_cubes(10)

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);


      //m_cube = Material(Material::Type::Neutral);
      
      for (std::size_t i{}; i < m_cubes.size(); ++i){
        m_cubes[i] = Material(Material::Type::Neutral);
        m_cubes[i].pos =  cubePositions[i];
        m_cubes[i].mat_model = glm::translate(m_cubes[i].mat_model, m_cubes[i].pos);
      }
      
      m_light.pos = m_light_source_translation;
      m_light.scale = glm::vec3(0.5f);
      m_light.mat_model = glm::translate(m_light.mat_model, m_light.pos);
      m_light.mat_model = glm::scale(m_light.mat_model, m_light.scale);



      if (!m_VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!m_FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      m_v_arr.bind();
      m_v_buff.bind(GL_ARRAY_BUFFER);
      m_v_buff.set_data(GL_ARRAY_BUFFER, m_Vertices, GL_STATIC_DRAW);

      m_v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 0);
      m_v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 3 * sizeof(float));
      m_v_arr.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 6 * sizeof(float));

      m_v_arr.enable(0);
      m_v_arr.enable(1);
      m_v_arr.enable(2);
      
      m_shader_program.Bind();
      m_diffuse_map.Bind(0);
      m_specular_map.Bind(1);
      
      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      m_camera.pitch = 12.9f; 
      m_camera.yaw = 50.83f; 

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));

    }

    ~TestLighting_Attenuation(){
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      m_camera.OnOpenGLRender();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = m_camera.GetViewMatrix();

      for (std::size_t i{}; i < m_cubes.size(); ++i)
      { //cube 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 0);
        m_shader_program.SetUniform1i("rendering_specular", 1);
        
        m_shader_program.SetUniformMat4f("model", m_cubes[i].mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        m_shader_program.SetUniformVec3f("material.color", m_cubes[i].color);
        m_shader_program.SetUniform1f("material.specular_power", m_cubes[i].specular_power);

        m_shader_program.SetUniformVec3f("light.color", m_light.color);
        m_shader_program.SetUniformVec3f("light.pos", m_light.pos);
        m_shader_program.SetUniformVec3f("light.ambient", m_light.ambient);
        m_shader_program.SetUniformVec3f("light.diffuse", m_light.diffuse);
        m_shader_program.SetUniformVec3f("light.specular", m_light.specular);


        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

        m_shader_program.SetUniform1i("material.diffuse", 0);
        m_shader_program.SetUniform1i("material.specular", 1);

        m_shader_program.SetUniform1f("light.atten_constant", 1.0f);
        m_shader_program.SetUniform1f("light.atten_linear", 0.09f);
        m_shader_program.SetUniform1f("light.atten_quadratic", 0.032f);


        
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      { // light 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 1);
        m_shader_program.SetUniformMat4f("model", m_light.mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        //m_shader_program.SetUniformVec3f("material.color", m_cube.color);
        //m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

        m_shader_program.SetUniformVec3f("light.color", m_light.color);
        m_shader_program.SetUniformVec3f("light.pos", m_light.pos);

        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
        
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      




    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
    }

    void OnImGuiRender(){}

    
  };



  class TestLighting_Flashlight {
    int m_window_width{};
    int m_window_height{};
    Camera m_camera;
    std::array<float, 6*6*(6+2)> m_Vertices{ //xyz, normals, Texture_xy
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
     
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 0.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
     -0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
    
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,     -1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,     -1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      1.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
    
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       1.0f, 1.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f

    };
    
    struct Light{
      glm::vec3 color;
      glm::mat4 mat_model;
      glm::vec3 scale;
      glm::vec3 pos;
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      Light()
      : 
      color(1.0f, 1.0f, 1.0f), 
      mat_model(1), 
      scale(0.5f, 0.5f, 0.5f),
      ambient(0.3f), diffuse(1.f), specular(1.f)
      {

      }
    };

    struct Material {
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      glm::vec3 pos;
      glm::vec3 color;
      glm::mat4 mat_model;
      float specular_power;
      enum class Type {
        Emerald, Pearl, Bronze, Gold, Cyan_Plastic, 
        Red_Plastic, Green_Rubber, Yellow_Rubber, Neutral, None
      };
      Material() : mat_model(0.f){}
      Material(Type type)
      : ambient(0.f), diffuse(1.f), specular(0.f), mat_model(1.f), pos(0.f)
      {
        switch (type){

          case Type::Emerald:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.f, 1.f, 0.f); // color of the object;
          break;

          case Type::Pearl:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 2.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::Bronze:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.7); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.722f, 0.337f, 0.145f); // color of the object;
          break;

          case Type::Gold:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.9); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9804f, 0.8824f, 0.0078f); // color of the object;
          break;

          case Type::Cyan_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.8f, 0.8f); // color of the object;
          break;

          case Type::Red_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 256.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.0f, 0.0f); // color of the object;
          break;

          case Type::Green_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Yellow_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Neutral:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::None:
            mat_model = glm::mat4(0.f);
          break;
        }  
      }
    };

    glm::vec3 cubePositions[10] = { // translations
      glm::vec3(0.0f, 0.0f, 0.0f),
      glm::vec3(2.0f, 5.0f, -15.0f),
      glm::vec3(-1.5f, -2.2f, -2.5f),
      glm::vec3(-3.8f, -2.0f, -12.3f),
      glm::vec3(2.4f, -0.4f, -3.5f),
      glm::vec3(-1.7f, 3.0f, -7.5f),
      glm::vec3(1.3f, -2.0f, -2.5f),
      glm::vec3(1.5f, 2.0f, -2.5f),
      glm::vec3(1.5f, 0.2f, -1.5f),
      glm::vec3(-1.3f, 1.0f, -1.5f)
    };

    glm::mat4 m_proj;
    std::vector<Material> m_cubes;
    Light m_light;

    glm::vec3 m_light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string m_VertexShaderSource;
    std::string m_FragmentShaderSource;

    bool m_VertexShaderSource_read_status;
    bool m_FragmentShaderSource_read_status;

    const char* m_v_src = m_VertexShaderSource.c_str();
    const char* m_f_src = m_FragmentShaderSource.c_str();

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
    ShaderProgram m_shader_program;

    VertexArray m_v_arr;
    VertexBuffer m_v_buff;
    Texture m_diffuse_map;
    Texture m_specular_map;
    public:
    static constexpr std::string_view NameString{"Flashlight"};
    
    TestLighting_Flashlight(GLFWwindow* window)
    : m_camera(window),
      
      m_VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_Flashlight/vertexshader.shader", m_VertexShaderSource)),
      m_FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_Flashlight/fragmentshader.shader", m_FragmentShaderSource)),
      
      m_vertex_shader(&m_v_src), 
      m_fragment_shader(&m_f_src),

      m_shader_program(m_vertex_shader, m_fragment_shader),
      m_specular_map("Assets/Steel_Frame.png"),
      m_diffuse_map("Assets/Wooden_Box_Steel_Frame.png"),
      m_cubes(10)

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);


      //m_cube = Material(Material::Type::Neutral);
      
      for (std::size_t i{}; i < m_cubes.size(); ++i){
        m_cubes[i] = Material(Material::Type::Neutral);
        m_cubes[i].pos =  cubePositions[i];
        m_cubes[i].mat_model = glm::translate(m_cubes[i].mat_model, m_cubes[i].pos);
      }
      
      m_light.pos = m_light_source_translation;
      m_light.scale = glm::vec3(0.5f);
      m_light.mat_model = glm::translate(m_light.mat_model, m_light.pos);
      m_light.mat_model = glm::scale(m_light.mat_model, m_light.scale);



      if (!m_VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!m_FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      m_v_arr.bind();
      m_v_buff.bind(GL_ARRAY_BUFFER);
      m_v_buff.set_data(GL_ARRAY_BUFFER, m_Vertices, GL_STATIC_DRAW);

      m_v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 0);
      m_v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 3 * sizeof(float));
      m_v_arr.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 6 * sizeof(float));

      m_v_arr.enable(0);
      m_v_arr.enable(1);
      m_v_arr.enable(2);
      
      m_shader_program.Bind();
      m_diffuse_map.Bind(0);
      m_specular_map.Bind(1);
      
      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      m_camera.pitch = 12.9f; 
      m_camera.yaw = 50.83f; 

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));

    }

    ~TestLighting_Flashlight(){
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      m_camera.OnOpenGLRender();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = m_camera.GetViewMatrix();

      for (std::size_t i{}; i < m_cubes.size(); ++i)
      { //cube 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 0);

        
        m_shader_program.SetUniformMat4f("model", m_cubes[i].mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        m_shader_program.SetUniformVec3f("material.color", m_cubes[i].color);
        m_shader_program.SetUniform1f("material.specular_power", m_cubes[i].specular_power);

        m_shader_program.SetUniformVec3f("light.color", m_light.color);
        m_shader_program.SetUniformVec3f("light.pos", m_camera.GetPosition());
        m_shader_program.SetUniformVec3f("light.direction", m_camera.cameraFront);
        m_shader_program.SetUniformVec3f("light.ambient", m_light.ambient);
        m_shader_program.SetUniformVec3f("light.diffuse", m_light.diffuse);
        m_shader_program.SetUniform1f("light.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("light.outerCutOff", glm::cos(glm::radians(15.5f)));

        m_shader_program.SetUniformVec3f("light.specular", m_light.specular);


        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

        m_shader_program.SetUniform1i("material.diffuse", 0);
        m_shader_program.SetUniform1i("material.specular", 1);

        m_shader_program.SetUniform1f("light.atten_constant", 1.0f);
        // m_shader_program.SetUniform1f("light.atten_linear", 0.09f);
        // m_shader_program.SetUniform1f("light.atten_quadratic", 0.032f);
        m_shader_program.SetUniform1f("light.atten_linear", 0.022f);
        m_shader_program.SetUniform1f("light.atten_quadratic", 0.0019f);


        
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      // { // light 

      //   m_shader_program.Bind();
      //   m_shader_program.SetUniform1i("rendering_light_source", 1);
      //   m_shader_program.SetUniformMat4f("model", m_light.mat_model);
      //   m_shader_program.SetUniformMat4f("view", view);
      //   m_shader_program.SetUniformMat4f("projection", m_proj);
      //   //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
      //   //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
      //   //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
      //   //m_shader_program.SetUniformVec3f("material.color", m_cube.color);
      //   //m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

      //   m_shader_program.SetUniformVec3f("light.color", m_light.color);
      //   m_shader_program.SetUniformVec3f("light.pos", m_light.pos);

      //   m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
        
      //   VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      // }

      




    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
    }

    void OnImGuiRender(){}

    
  };



    class TestLighting_MultipleLights {
    int m_window_width{};
    int m_window_height{};
    Camera m_camera;
    std::array<float, 6*6*(6+2)> m_Vertices{ //xyz, normals, Texture_xy
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
     
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 0.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
     -0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
    
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,     -1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,     -1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      1.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
    
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       1.0f, 1.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f

    };
    
    
    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
    };

    struct Material {
      glm::vec3 ambient;
      glm::vec3 diffuse;
      glm::vec3 specular;
      glm::vec3 pos;
      glm::vec3 color;
      glm::mat4 mat_model;
      float specular_power;
      enum class Type {
        Emerald, Pearl, Bronze, Gold, Cyan_Plastic, 
        Red_Plastic, Green_Rubber, Yellow_Rubber, Neutral, None
      };
      Material() : mat_model(0.f){}
      Material(Type type)
      : ambient(0.f), diffuse(1.f), specular(0.f), mat_model(1.f), pos(0.f)
      {
        switch (type){

          case Type::Emerald:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.f, 1.f, 0.f); // color of the object;
          break;

          case Type::Pearl:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
            specular_power = 2.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::Bronze:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.7); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.722f, 0.337f, 0.145f); // color of the object;
          break;

          case Type::Gold:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.9); // less = less shine brightness, more = more shine brightness
            specular_power = 64.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9804f, 0.8824f, 0.0078f); // color of the object;
          break;

          case Type::Cyan_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.8f, 0.8f); // color of the object;
          break;

          case Type::Red_Plastic:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 256.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.0f, 0.0f); // color of the object;
          break;

          case Type::Green_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.0f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Yellow_Rubber:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 128.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.0f); // color of the object;
          break;

          case Type::Neutral:
            ambient = glm::vec3(0.1); // less = dark, more = bright
            specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
            specular_power = 32.f; // area of shine, less = more area, more = less area,
            color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
          break;

          case Type::None:
            mat_model = glm::mat4(0.f);
          break;
        }  
      }
    };

    glm::vec3 cubePositions[10] = { // translations
      glm::vec3(0.0f, 0.0f, 0.0f),
      glm::vec3(2.0f, 5.0f, -15.0f),
      glm::vec3(-1.5f, -2.2f, -2.5f),
      glm::vec3(-3.8f, -2.0f, -12.3f),
      glm::vec3(2.4f, -0.4f, -3.5f),
      glm::vec3(-1.7f, 3.0f, -7.5f),
      glm::vec3(1.3f, -2.0f, -2.5f),
      glm::vec3(1.5f, 2.0f, -2.5f),
      glm::vec3(1.5f, 0.2f, -1.5f),
      glm::vec3(-1.3f, 1.0f, -1.5f)
    };

    glm::mat4 m_proj;
    std::vector<Material> m_cubes;

    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;

    glm::vec3 m_light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string m_VertexShaderSource;
    std::string m_FragmentShaderSource;

    bool m_VertexShaderSource_read_status;
    bool m_FragmentShaderSource_read_status;

    const char* m_v_src = m_VertexShaderSource.c_str();
    const char* m_f_src = m_FragmentShaderSource.c_str();

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
    ShaderProgram m_shader_program;

    VertexArray m_v_arr;
    VertexBuffer m_v_buff;
    Texture m_diffuse_map;
    Texture m_specular_map;
    public:
    static constexpr std::string_view NameString{"Multiple Lights"};
    
    TestLighting_MultipleLights(GLFWwindow* window)
    : m_camera(window),
      
      m_VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_MultipleLights/vertexshader.shader", m_VertexShaderSource)),
      m_FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestLighting_MultipleLights/fragmentshader.shader", m_FragmentShaderSource)),
      
      m_vertex_shader(&m_v_src), 
      m_fragment_shader(&m_f_src),

      m_shader_program(m_vertex_shader, m_fragment_shader),
      m_specular_map("Assets/Steel_Frame.png"),
      m_diffuse_map("Assets/Wooden_Box_Steel_Frame.png"),
      m_cubes(10)

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);


      //m_cube = Material(Material::Type::Neutral);
      
      for (std::size_t i{}; i < m_cubes.size(); ++i){
        m_cubes[i] = Material(Material::Type::Neutral);
        m_cubes[i].pos =  cubePositions[i];
        m_cubes[i].mat_model = glm::translate(m_cubes[i].mat_model, m_cubes[i].pos);
      }

      // initializing sun
      m_sun.direction = glm::vec3(1.f, 1.f, -1.f);
      m_sun.color = glm::vec3(255.f/255.f, 229.f/255.f, 200.f/255.f);
      m_sun.ambient = m_sun.color - glm::vec3(0.7); // darken the ambient
      m_sun.diffuse = m_sun.color;
      m_sun.specular = m_sun.color;


      // initializing bulb
      m_bulb.pos = m_light_source_translation;      
      m_bulb.scale = glm::vec3(0.5f);
      m_bulb.mat_model = glm::mat4(1);
      m_bulb.mat_model = glm::translate(m_bulb.mat_model, m_bulb.pos);
      m_bulb.mat_model = glm::scale(m_bulb.mat_model, m_bulb.scale);
      m_bulb.color = glm::vec3(1.0f);
      m_bulb.ambient = m_bulb.color - glm::vec3(0.9);
      m_bulb.diffuse = m_bulb.color;
      m_bulb.specular = m_bulb.color;
      m_bulb.atten_constant = 1.0f;
      m_bulb.atten_linear = 0.09f;
      m_bulb.atten_quadratic = 0.032f;

      // initializing flashlight
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;





      if (!m_VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!m_FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      m_v_arr.bind();
      m_v_buff.bind(GL_ARRAY_BUFFER);
      m_v_buff.set_data(GL_ARRAY_BUFFER, m_Vertices, GL_STATIC_DRAW);

      m_v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 0);
      m_v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 3 * sizeof(float));
      m_v_arr.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 6 * sizeof(float));

      m_v_arr.enable(0);
      m_v_arr.enable(1);
      m_v_arr.enable(2);
      
      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      m_diffuse_map.Bind(0);
      m_specular_map.Bind(1);
      
      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      m_camera.pitch = 12.9f; 
      m_camera.yaw = 50.83f; 

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));

    }

    ~TestLighting_MultipleLights(){
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      m_camera.OnOpenGLRender();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = m_camera.GetViewMatrix();
      DisableGLErrorPrinting();
      for (std::size_t i{}; i < m_cubes.size(); ++i)
      { //cube 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 0);

        m_shader_program.SetUniformMat4f("model", m_cubes[i].mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        
        // setting materials
        m_shader_program.SetUniformVec3f("material.color", m_cubes[i].color);
        m_shader_program.SetUniform1f("material.specular_power", m_cubes[i].specular_power);
        m_shader_program.SetUniform1i("material.diffuse", 0); // texture slots
        m_shader_program.SetUniform1i("material.specular", 1); // texture slots

        // setting directional light
        m_shader_program.SetUniformVec3f("sun.direction", m_sun.direction);
        m_shader_program.SetUniformVec3f("sun.ambient", m_sun.ambient);
        m_shader_program.SetUniformVec3f("sun.diffuse", m_sun.diffuse);
        m_shader_program.SetUniformVec3f("sun.specular", m_sun.specular);
        m_shader_program.SetUniformVec3f("sun.color", m_sun.color);

        // setting point light
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

        // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));




        // setting camera
        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

        // m_shader_program.SetUniform1f("light.atten_constant", 1.0f);
        // // m_shader_program.SetUniform1f("light.atten_linear", 0.09f);
        // // m_shader_program.SetUniform1f("light.atten_quadratic", 0.032f);
        // m_shader_program.SetUniform1f("light.atten_linear", 0.022f);
        // m_shader_program.SetUniform1f("light.atten_quadratic", 0.0019f);


        
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      { // light 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 1);
        m_shader_program.SetUniformMat4f("model", m_bulb.mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        //m_shader_program.SetUniformVec3f("material.color", m_cube.color);
        //m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);

        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
     
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));

      }

      



      EnableGLErrorPrinting();
    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
    }

    void OnImGuiRender(){}

    
  };




class TestModelLoading {
    int m_window_width{};
    int m_window_height{};
    GLFWwindow* m_window;
    Camera m_camera;
    std::array<float, 6*6*(6+2)> m_Vertices{ //xyz, normals, Texture_xy
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
     
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 0.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
     -0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
    
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,     -1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,     -1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      1.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
    
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       1.0f, 1.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f

    };
    
    
    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
      bool enabled;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
      bool enabled;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
      bool enabled;
    };

    // struct Material {
    //   glm::vec3 ambient;
    //   glm::vec3 diffuse;
    //   glm::vec3 specular;
    //   glm::vec3 pos;
    //   glm::vec3 color;
    //   glm::mat4 mat_model;
    //   float specular_power;
    //   enum class Type {
    //     Emerald, Pearl, Bronze, Gold, Cyan_Plastic, 
    //     Red_Plastic, Green_Rubber, Yellow_Rubber, Neutral, None
    //   };
    //   Material() : mat_model(0.f){}
    //   Material(Type type)
    //   : ambient(0.f), diffuse(1.f), specular(0.f), mat_model(1.f), pos(0.f)
    //   {
    //     switch (type){

    //       case Type::Emerald:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
    //         specular_power = 64.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.f, 1.f, 0.f); // color of the object;
    //       break;

    //       case Type::Pearl:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
    //         specular_power = 2.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
    //       break;

    //       case Type::Bronze:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.7); // less = less shine brightness, more = more shine brightness
    //         specular_power = 32.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.722f, 0.337f, 0.145f); // color of the object;
    //       break;

    //       case Type::Gold:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.9); // less = less shine brightness, more = more shine brightness
    //         specular_power = 64.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9804f, 0.8824f, 0.0078f); // color of the object;
    //       break;

    //       case Type::Cyan_Plastic:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 128.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.0f, 0.8f, 0.8f); // color of the object;
    //       break;

    //       case Type::Red_Plastic:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 256.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.0f, 0.0f); // color of the object;
    //       break;

    //       case Type::Green_Rubber:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 128.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.0f, 0.9f, 0.0f); // color of the object;
    //       break;

    //       case Type::Yellow_Rubber:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 128.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.9f, 0.0f); // color of the object;
    //       break;

    //       case Type::Neutral:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 32.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
    //       break;

    //       case Type::None:
    //         mat_model = glm::mat4(0.f);
    //       break;
    //     }  
    //   }
    // };

    // glm::vec3 cubePositions[10] = { // translations
    //   glm::vec3(0.0f, 0.0f, 0.0f),
    //   glm::vec3(2.0f, 5.0f, -15.0f),
    //   glm::vec3(-1.5f, -2.2f, -2.5f),
    //   glm::vec3(-3.8f, -2.0f, -12.3f),
    //   glm::vec3(2.4f, -0.4f, -3.5f),
    //   glm::vec3(-1.7f, 3.0f, -7.5f),
    //   glm::vec3(1.3f, -2.0f, -2.5f),
    //   glm::vec3(1.5f, 2.0f, -2.5f),
    //   glm::vec3(1.5f, 0.2f, -1.5f),
    //   glm::vec3(-1.3f, 1.0f, -1.5f)
    // };

    glm::mat4 m_proj;
    // std::vector<Material> m_cubes;

    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;

    glm::vec3 m_light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string m_VertexShaderSource;
    std::string m_FragmentShaderSource;

    bool m_VertexShaderSource_read_status;
    bool m_FragmentShaderSource_read_status;

    const char* m_v_src = m_VertexShaderSource.c_str();
    const char* m_f_src = m_FragmentShaderSource.c_str();

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
    ShaderProgram m_shader_program;

    VertexArray m_v_arr;
    VertexBuffer m_v_buff;
    // Texture m_diffuse_map;
    // Texture m_specular_map;
    Model bag;
    public:
    static constexpr std::string_view NameString{"Model Loading"};
    
    TestModelLoading(GLFWwindow* window)
    : m_window(window),
      m_camera(window),
      
      m_VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestModelLoading/vertexshader.shader", m_VertexShaderSource)),
      m_FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestModelLoading/fragmentshader.shader", m_FragmentShaderSource)),
      
      m_vertex_shader(&m_v_src), 
      m_fragment_shader(&m_f_src),

      m_shader_program(m_vertex_shader, m_fragment_shader),
      // m_specular_map("Assets/Steel_Frame.png"),
      // m_diffuse_map("Assets/Wooden_Box_Steel_Frame.png"),
       // m_cubes(10), 
       bag("Assets/3D/backpack/backpack.obj")

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);


      //m_cube = Material(Material::Type::Neutral);
      
      // for (std::size_t i{}; i < m_cubes.size(); ++i){
      //   m_cubes[i] = Material(Material::Type::Neutral);
      //   m_cubes[i].pos =  cubePositions[i];
      //   m_cubes[i].mat_model = glm::translate(m_cubes[i].mat_model, m_cubes[i].pos);
      // }

      // // initializing sun
      m_sun.enabled = true;
      // m_sun.direction = glm::vec3(1.f, 1.f, -1.f);
      // m_sun.color = glm::vec3(255.f/255.f, 229.f/255.f, 200.f/255.f);
      // m_sun.ambient = m_sun.color - glm::vec3(0.7); // darken the ambient
      // m_sun.diffuse = m_sun.color;
      // m_sun.specular = m_sun.color;


      // initializing bulb
      m_bulb.enabled = true;
      m_bulb.pos = m_light_source_translation;      
      m_bulb.scale = glm::vec3(0.5f);
      m_bulb.mat_model = glm::mat4(1);
      m_bulb.mat_model = glm::translate(m_bulb.mat_model, m_bulb.pos);
      m_bulb.mat_model = glm::scale(m_bulb.mat_model, m_bulb.scale);
      m_bulb.color = glm::vec3(1.0f);
      m_bulb.ambient = m_bulb.color - glm::vec3(0.9);
      m_bulb.diffuse = m_bulb.color;
      m_bulb.specular = m_bulb.color;
      m_bulb.atten_constant = 1.0f;
      m_bulb.atten_linear = 0.09f;
      m_bulb.atten_quadratic = 0.032f;

      // // initializing flashlight
      m_flashlight.enabled = true;
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;





      if (!m_VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!m_FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      m_v_arr.bind();
      m_v_buff.bind(GL_ARRAY_BUFFER);
      m_v_buff.set_data(GL_ARRAY_BUFFER, m_Vertices, GL_STATIC_DRAW);

      m_v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 0);
      m_v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 3 * sizeof(float));
      m_v_arr.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 6 * sizeof(float));

      m_v_arr.enable(0);
      m_v_arr.enable(1);
      m_v_arr.enable(2);
      
      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      // m_diffuse_map.Bind(0);
      // m_specular_map.Bind(1);
      
      m_camera.SetCameraEnabled();
      //m_camera.SetDragStyleCamera();
      //m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      m_camera.SetCursorInvisible(); 
      // allow proper keyboard and mouse sharing with imgui
      //m_camera.SetMouseSharedWithImGui();
      //m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(0.0f, 0.0f, 5.58f);
      //m_camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      
      //m_camera.pitch = 12.9f; 
      //m_camera.yaw = 50.83f; 

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      
    }

    ~TestModelLoading(){
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      
      
      m_camera.OnOpenGLRender();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = m_camera.GetViewMatrix();
      // DisableGLErrorPrinting();
      // for (std::size_t i{}; i < m_cubes.size(); ++i)
      // { //cube 

      
      // m_shader_program.SetUniform1i("rendering_light_source", 0);
      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      m_shader_program.SetUniform1i("rendering_light_source", 0);

      m_shader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_shader_program.SetUniformMat4f("view", view);
      m_shader_program.SetUniformMat4f("projection", m_proj);

      //   //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
      //   //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
      //   //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        
      //   // setting materials
      //   m_shader_program.SetUniformVec3f("material.color", m_cubes[i].color);
      //   m_shader_program.SetUniform1f("material.specular_power", m_cubes[i].specular_power);
      //   m_shader_program.SetUniform1i("material.diffuse", 0); // texture slots
      //   m_shader_program.SetUniform1i("material.specular", 1); // texture slots

      //   // setting directional light
      m_shader_program.SetUniform1i("sun.enabled", m_sun.enabled);
        m_shader_program.SetUniformVec3f("sun.direction", glm::vec3(-1.f, 1.f, 3.f));
        m_shader_program.SetUniformVec3f("sun.ambient", glm::vec3(0.1f));
        m_shader_program.SetUniformVec3f("sun.diffuse", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.specular", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.color", glm::vec3(1.f));



      //   // setting point light
        m_shader_program.SetUniform1i("bulb.enabled", m_bulb.enabled);
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

      //   // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;
        m_shader_program.SetUniform1i("flashlight.enabled", m_flashlight.enabled);

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));




      //   // setting camera
      m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

      //   // m_shader_program.SetUniform1f("light.atten_constant", 1.0f);
      //   // // m_shader_program.SetUniform1f("light.atten_linear", 0.09f);
      //   // // m_shader_program.SetUniform1f("light.atten_quadratic", 0.032f);
      //   // m_shader_program.SetUniform1f("light.atten_linear", 0.022f);
      //   // m_shader_program.SetUniform1f("light.atten_quadratic", 0.0019f);


        
      //   VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));
        bag.Draw(m_shader_program);
      // }

      { // light 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 1);
        m_shader_program.SetUniformMat4f("model", m_bulb.mat_model);
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        //m_shader_program.SetUniformVec3f("material.color", m_cube.color);
        //m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);

        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
        
        m_v_arr.bind();
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));
        m_v_arr.Unbind();
      }

      



      // EnableGLErrorPrinting();
    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
      
      // flashlight on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_F, false)){
        m_flashlight.enabled = !m_flashlight.enabled;
      }
      
      // bulb on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_B, false)){
        m_bulb.enabled = !m_bulb.enabled;
      }

      // sun on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_U, false)){
        m_sun.enabled = !m_sun.enabled;
      }

    }

    void OnImGuiRender(){
      ImGui::Text("Press ESC to disable camera and control mouse cursor");
      ImGui::Text("Press F to toggle flashlight on/off");
      ImGui::Text("Press G to toggle bulb on/off");
      ImGui::Text("Press U to toggle sun on/off");

      

    }

    
  };




class TestDepthTesting {
    int m_window_width{};
    int m_window_height{};
    GLFWwindow* m_window;
    Camera m_camera;
    std::array<float, 6*6*(6+2)> m_Vertices{ //xyz, normals, Texture_xy
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
     
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 0.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
     -0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
    
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,     -1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,     -1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      1.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
    
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       1.0f, 1.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f

    };
    
    
    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
      bool enabled;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
      bool enabled;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
      bool enabled;
    };

    // struct Material {
    //   glm::vec3 ambient;
    //   glm::vec3 diffuse;
    //   glm::vec3 specular;
    //   glm::vec3 pos;
    //   glm::vec3 color;
    //   glm::mat4 mat_model;
    //   float specular_power;
    //   enum class Type {
    //     Emerald, Pearl, Bronze, Gold, Cyan_Plastic, 
    //     Red_Plastic, Green_Rubber, Yellow_Rubber, Neutral, None
    //   };
    //   Material() : mat_model(0.f){}
    //   Material(Type type)
    //   : ambient(0.f), diffuse(1.f), specular(0.f), mat_model(1.f), pos(0.f)
    //   {
    //     switch (type){

    //       case Type::Emerald:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
    //         specular_power = 64.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.f, 1.f, 0.f); // color of the object;
    //       break;

    //       case Type::Pearl:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
    //         specular_power = 2.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
    //       break;

    //       case Type::Bronze:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.7); // less = less shine brightness, more = more shine brightness
    //         specular_power = 32.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.722f, 0.337f, 0.145f); // color of the object;
    //       break;

    //       case Type::Gold:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.9); // less = less shine brightness, more = more shine brightness
    //         specular_power = 64.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9804f, 0.8824f, 0.0078f); // color of the object;
    //       break;

    //       case Type::Cyan_Plastic:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 128.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.0f, 0.8f, 0.8f); // color of the object;
    //       break;

    //       case Type::Red_Plastic:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 256.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.0f, 0.0f); // color of the object;
    //       break;

    //       case Type::Green_Rubber:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 128.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.0f, 0.9f, 0.0f); // color of the object;
    //       break;

    //       case Type::Yellow_Rubber:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 128.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.9f, 0.0f); // color of the object;
    //       break;

    //       case Type::Neutral:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 32.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
    //       break;

    //       case Type::None:
    //         mat_model = glm::mat4(0.f);
    //       break;
    //     }  
    //   }
    // };

    // glm::vec3 cubePositions[10] = { // translations
    //   glm::vec3(0.0f, 0.0f, 0.0f),
    //   glm::vec3(2.0f, 5.0f, -15.0f),
    //   glm::vec3(-1.5f, -2.2f, -2.5f),
    //   glm::vec3(-3.8f, -2.0f, -12.3f),
    //   glm::vec3(2.4f, -0.4f, -3.5f),
    //   glm::vec3(-1.7f, 3.0f, -7.5f),
    //   glm::vec3(1.3f, -2.0f, -2.5f),
    //   glm::vec3(1.5f, 2.0f, -2.5f),
    //   glm::vec3(1.5f, 0.2f, -1.5f),
    //   glm::vec3(-1.3f, 1.0f, -1.5f)
    // };

    glm::mat4 m_proj;
    // std::vector<Material> m_cubes;

    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;

    glm::vec3 m_light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string m_VertexShaderSource;
    std::string m_FragmentShaderSource;

    bool m_VertexShaderSource_read_status;
    bool m_FragmentShaderSource_read_status;

    bool visualize_depth_buffer = false;
    bool linearize_depth_buffer = false;

    const char* m_v_src = m_VertexShaderSource.c_str();
    const char* m_f_src = m_FragmentShaderSource.c_str();

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
    ShaderProgram m_shader_program;

    VertexArray m_v_arr;
    VertexBuffer m_v_buff;
    // Texture m_diffuse_map;
    // Texture m_specular_map;
    Model DepthScene;
    public:
    static constexpr std::string_view NameString{"Depth Testing"};
    
    TestDepthTesting(GLFWwindow* window)
    : m_window(window),
      m_camera(window),
      
      m_VertexShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestDepthTesting/vertexshader.shader", m_VertexShaderSource)),
      m_FragmentShaderSource_read_status(ShaderInput::ReadFromFile("dependencies/test_Shaders/TestDepthTesting/fragmentshader.shader", m_FragmentShaderSource)),
      
      m_vertex_shader(&m_v_src), 
      m_fragment_shader(&m_f_src),

      m_shader_program(m_vertex_shader, m_fragment_shader),
      // m_specular_map("Assets/Steel_Frame.png"),
      // m_diffuse_map("Assets/Wooden_Box_Steel_Frame.png"),
       // m_cubes(10), 
       DepthScene("Assets/3D/Depth_Testing/Depth_Testing.obj")

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);


      //m_cube = Material(Material::Type::Neutral);
      
      // for (std::size_t i{}; i < m_cubes.size(); ++i){
      //   m_cubes[i] = Material(Material::Type::Neutral);
      //   m_cubes[i].pos =  cubePositions[i];
      //   m_cubes[i].mat_model = glm::translate(m_cubes[i].mat_model, m_cubes[i].pos);
      // }

      // // initializing sun
      m_sun.enabled = true;
      // m_sun.direction = glm::vec3(1.f, 1.f, -1.f);
      // m_sun.color = glm::vec3(255.f/255.f, 229.f/255.f, 200.f/255.f);
      // m_sun.ambient = m_sun.color - glm::vec3(0.7); // darken the ambient
      // m_sun.diffuse = m_sun.color;
      // m_sun.specular = m_sun.color;


      // initializing bulb
      m_bulb.enabled = true;
      m_bulb.pos = m_light_source_translation;      
      m_bulb.scale = glm::vec3(0.5f);
      m_bulb.mat_model = glm::mat4(1);
      m_bulb.mat_model = glm::translate(m_bulb.mat_model, m_bulb.pos);
      m_bulb.mat_model = glm::scale(m_bulb.mat_model, m_bulb.scale);
      m_bulb.color = glm::vec3(1.0f);
      m_bulb.ambient = m_bulb.color - glm::vec3(0.9);
      m_bulb.diffuse = m_bulb.color;
      m_bulb.specular = m_bulb.color;
      m_bulb.atten_constant = 1.0f;
      m_bulb.atten_linear = 0.09f;
      m_bulb.atten_quadratic = 0.032f;

      // // initializing flashlight
      m_flashlight.enabled = true;
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;





      if (!m_VertexShaderSource_read_status) std::cout << "Failed to read Vertex Shader\n";
      if (!m_FragmentShaderSource_read_status) std::cout << "Failed to read Fragment Shader\n";

      m_v_arr.bind();
      m_v_buff.bind(GL_ARRAY_BUFFER);
      m_v_buff.set_data(GL_ARRAY_BUFFER, m_Vertices, GL_STATIC_DRAW);

      m_v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 0);
      m_v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 3 * sizeof(float));
      m_v_arr.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 6 * sizeof(float));

      m_v_arr.enable(0);
      m_v_arr.enable(1);
      m_v_arr.enable(2);
      
      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      // m_diffuse_map.Bind(0);
      // m_specular_map.Bind(1);
      
      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      //m_camera.SetCursorInvisible(); 
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(0.0f, 3.0f, 5.58f);
      //m_camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      
      //m_camera.pitch = 12.9f; 
      //m_camera.yaw = 50.83f; 

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      
    }

    ~TestDepthTesting(){
      VALIDATE_GL_(glDepthFunc(GL_LESS)); // restore default depth function
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      
      
      m_camera.OnOpenGLRender();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      glm::mat4 view = m_camera.GetViewMatrix();
      // DisableGLErrorPrinting();
      // for (std::size_t i{}; i < m_cubes.size(); ++i)
      // { //cube 

      
      // m_shader_program.SetUniform1i("rendering_light_source", 0);
      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      m_shader_program.SetUniform1i("rendering_light_source", 0);

      m_shader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_shader_program.SetUniformMat4f("view", view);
      m_shader_program.SetUniformMat4f("projection", m_proj);

      //   //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
      //   //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
      //   //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        
      //   // setting materials
      //   m_shader_program.SetUniformVec3f("material.color", m_cubes[i].color);
      //   m_shader_program.SetUniform1f("material.specular_power", m_cubes[i].specular_power);
      //   m_shader_program.SetUniform1i("material.diffuse", 0); // texture slots
      //   m_shader_program.SetUniform1i("material.specular", 1); // texture slots

      //   // setting directional light
      m_shader_program.SetUniform1i("sun.enabled", m_sun.enabled);
        m_shader_program.SetUniformVec3f("sun.direction", glm::vec3(-1.f, 1.f, 3.f));
        m_shader_program.SetUniformVec3f("sun.ambient", glm::vec3(0.1f));
        m_shader_program.SetUniformVec3f("sun.diffuse", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.specular", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.color", glm::vec3(1.f));



      //   // setting point light
        m_shader_program.SetUniform1i("bulb.enabled", 0); // will be disabled for this scene
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

      //   // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;
        m_shader_program.SetUniform1i("flashlight.enabled", m_flashlight.enabled);

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));




      //   // setting camera
      m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

      //   // m_shader_program.SetUniform1f("light.atten_constant", 1.0f);
      //   // // m_shader_program.SetUniform1f("light.atten_linear", 0.09f);
      //   // // m_shader_program.SetUniform1f("light.atten_quadratic", 0.032f);
      //   // m_shader_program.SetUniform1f("light.atten_linear", 0.022f);
      //   // m_shader_program.SetUniform1f("light.atten_quadratic", 0.0019f);


        
      //   VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));
        DepthScene.Draw(m_shader_program);
      // }

      { // light 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 1);
        m_shader_program.SetUniformMat4f("model", glm::mat4(0.f));
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        //m_shader_program.SetUniformVec3f("material.color", m_cube.color);
        //m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);

        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
        
        m_v_arr.bind();
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));
        m_v_arr.Unbind();
      }

      



      // EnableGLErrorPrinting();
    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
      
      // flashlight on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_F, false)){
        m_flashlight.enabled = !m_flashlight.enabled;
      }
      
      // // bulb on/off control
      // if (ImGui::IsKeyPressed(ImGuiKey_B, false)){
      //   m_bulb.enabled = !m_bulb.enabled;
      // }

      // sun on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_U, false)){
        m_sun.enabled = !m_sun.enabled;
      }

    }

    void OnImGuiRender(){
      ImGui::Text("Press ESC to disable camera and control mouse cursor");
      ImGui::Text("Press F to toggle flashlight on/off");
      // ImGui::Text("Press G to toggle bulb on/off");
      ImGui::Text("Press U to toggle sun on/off");

      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();

      // DEPTH TESING TOGGLES

      ImGui::Text("Depth Testing Toggles :");
      ImGui::Spacing();

      if(ImGui::Button("DepthFunc: GL_ALWAYS")){
        VALIDATE_GL_(glDepthFunc(GL_ALWAYS));
      } 
      if(ImGui::Button("DepthFunc: GL_NEVER")){
        VALIDATE_GL_(glDepthFunc(GL_NEVER));
      }
      if(ImGui::Button("DepthFunc: GL_LESS")){
        VALIDATE_GL_(glDepthFunc(GL_LESS));
      }
      if(ImGui::Button("DepthFunc: GL_EQUAL")){
        VALIDATE_GL_(glDepthFunc(GL_EQUAL));
      }
      if(ImGui::Button("DepthFunc: GL_LEQUAL")){
        VALIDATE_GL_(glDepthFunc(GL_LEQUAL));
      }
      if(ImGui::Button("DepthFunc: GL_GREATER")){
        VALIDATE_GL_(glDepthFunc(GL_GREATER));
      }
      if(ImGui::Button("DepthFunc: GL_NOTEQUAL")){
        VALIDATE_GL_(glDepthFunc(GL_NOTEQUAL));
      }
      if(ImGui::Button("DepthFunc: GL_GEQUAL")){
        VALIDATE_GL_(glDepthFunc(GL_GEQUAL));
      }

      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      
      if(!visualize_depth_buffer && ImGui::Button("Visualize Depth Buffer")) 
        visualize_depth_buffer = true;
     
      if(visualize_depth_buffer && ImGui::Button("Disable Depth Buffer Visualization"))
        visualize_depth_buffer = false;
        
      
      if (visualize_depth_buffer) {
        if (!linearize_depth_buffer && ImGui::Button("Linearize Depth Buffer [near ---> far]"))
          linearize_depth_buffer = true;
        
        if (linearize_depth_buffer && ImGui::Button("Don't Linearize Depth Buffer [near ---> far]"))
          linearize_depth_buffer = false;  
      }

     

      m_shader_program.SetUniform1i("visualize_depth_buffer", static_cast<int>(visualize_depth_buffer));
      m_shader_program.SetUniform1i("linearize_depth_buffer", static_cast<int>(linearize_depth_buffer));

    }

    
  };




  class TestStencilTesting {
    int m_window_width{};
    int m_window_height{};
    GLFWwindow* m_window;
    Camera m_camera;
    std::array<float, 6*6*(6+2)> m_Vertices{ //xyz, normals, Texture_xy
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
     
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 0.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
     -0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
    
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,     -1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,     -1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      1.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
    
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       1.0f, 1.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f

    };
    
    
    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
      bool enabled;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
      bool enabled;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
      bool enabled;
    };

    // struct Material {
    //   glm::vec3 ambient;
    //   glm::vec3 diffuse;
    //   glm::vec3 specular;
    //   glm::vec3 pos;
    //   glm::vec3 color;
    //   glm::mat4 mat_model;
    //   float specular_power;
    //   enum class Type {
    //     Emerald, Pearl, Bronze, Gold, Cyan_Plastic, 
    //     Red_Plastic, Green_Rubber, Yellow_Rubber, Neutral, None
    //   };
    //   Material() : mat_model(0.f){}
    //   Material(Type type)
    //   : ambient(0.f), diffuse(1.f), specular(0.f), mat_model(1.f), pos(0.f)
    //   {
    //     switch (type){

    //       case Type::Emerald:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
    //         specular_power = 64.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.f, 1.f, 0.f); // color of the object;
    //       break;

    //       case Type::Pearl:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.5); // less = less shine brightness, more = more shine brightness
    //         specular_power = 2.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
    //       break;

    //       case Type::Bronze:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.7); // less = less shine brightness, more = more shine brightness
    //         specular_power = 32.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.722f, 0.337f, 0.145f); // color of the object;
    //       break;

    //       case Type::Gold:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.9); // less = less shine brightness, more = more shine brightness
    //         specular_power = 64.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9804f, 0.8824f, 0.0078f); // color of the object;
    //       break;

    //       case Type::Cyan_Plastic:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 128.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.0f, 0.8f, 0.8f); // color of the object;
    //       break;

    //       case Type::Red_Plastic:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 256.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.0f, 0.0f); // color of the object;
    //       break;

    //       case Type::Green_Rubber:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 128.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.0f, 0.9f, 0.0f); // color of the object;
    //       break;

    //       case Type::Yellow_Rubber:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 128.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.9f, 0.0f); // color of the object;
    //       break;

    //       case Type::Neutral:
    //         ambient = glm::vec3(0.1); // less = dark, more = bright
    //         specular = glm::vec3(0.4); // less = less shine brightness, more = more shine brightness
    //         specular_power = 32.f; // area of shine, less = more area, more = less area,
    //         color = glm::vec3(0.9f, 0.9f, 0.9f); // color of the object;
    //       break;

    //       case Type::None:
    //         mat_model = glm::mat4(0.f);
    //       break;
    //     }  
    //   }
    // };

    // glm::vec3 cubePositions[10] = { // translations
    //   glm::vec3(0.0f, 0.0f, 0.0f),
    //   glm::vec3(2.0f, 5.0f, -15.0f),
    //   glm::vec3(-1.5f, -2.2f, -2.5f),
    //   glm::vec3(-3.8f, -2.0f, -12.3f),
    //   glm::vec3(2.4f, -0.4f, -3.5f),
    //   glm::vec3(-1.7f, 3.0f, -7.5f),
    //   glm::vec3(1.3f, -2.0f, -2.5f),
    //   glm::vec3(1.5f, 2.0f, -2.5f),
    //   glm::vec3(1.5f, 0.2f, -1.5f),
    //   glm::vec3(-1.3f, 1.0f, -1.5f)
    // };

    glm::mat4 m_proj;
    // std::vector<Material> m_cubes;

    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;

    glm::vec3 m_light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string m_VertexShaderSource;
    std::string m_FragmentShaderSource;

    bool visualize_depth_buffer = false;
    bool linearize_depth_buffer = false;

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
    
    ShaderVertex m_outlinevertex_shader;
    ShaderFragment m_outlinefragment_shader;
    
    ShaderProgram m_shader_program;
    ShaderProgram m_outlineshader_program;

    VertexArray m_v_arr;
    VertexBuffer m_v_buff;
    
    Model Container1;
    Model Container2;
    Model Plane;
    public:
    static constexpr std::string_view NameString{"Stencil Testing"};
    
    TestStencilTesting(GLFWwindow* window)
    : m_window(window),
      m_camera(window),
      
      m_vertex_shader("dependencies/test_Shaders/TestStencilTesting/vertexshader.shader"),
      m_fragment_shader("dependencies/test_Shaders/TestStencilTesting/fragmentshader.shader"),
      m_outlinevertex_shader("dependencies/test_Shaders/TestStencilTesting/outlinevertexshader.shader"),
      m_outlinefragment_shader("dependencies/test_Shaders/TestStencilTesting/outlinefragmentshader.shader"),

      m_shader_program(m_vertex_shader, m_fragment_shader),
      m_outlineshader_program(m_outlinevertex_shader, m_outlinefragment_shader),
      
      Container1("Assets/3D/Stencil_Testing/Container1.obj"),
      Container2("Assets/3D/Stencil_Testing/Container2.obj"),
      Plane("Assets/3D/Stencil_Testing/Plane.obj")

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);


      //m_cube = Material(Material::Type::Neutral);
      
      // for (std::size_t i{}; i < m_cubes.size(); ++i){
      //   m_cubes[i] = Material(Material::Type::Neutral);
      //   m_cubes[i].pos =  cubePositions[i];
      //   m_cubes[i].mat_model = glm::translate(m_cubes[i].mat_model, m_cubes[i].pos);
      // }

      // // initializing sun
      m_sun.enabled = true;
      // m_sun.direction = glm::vec3(1.f, 1.f, -1.f);
      // m_sun.color = glm::vec3(255.f/255.f, 229.f/255.f, 200.f/255.f);
      // m_sun.ambient = m_sun.color - glm::vec3(0.7); // darken the ambient
      // m_sun.diffuse = m_sun.color;
      // m_sun.specular = m_sun.color;


      // initializing bulb
      m_bulb.enabled = true;
      m_bulb.pos = m_light_source_translation;      
      m_bulb.scale = glm::vec3(0.5f);
      m_bulb.mat_model = glm::mat4(1);
      m_bulb.mat_model = glm::translate(m_bulb.mat_model, m_bulb.pos);
      m_bulb.mat_model = glm::scale(m_bulb.mat_model, m_bulb.scale);
      m_bulb.color = glm::vec3(1.0f);
      m_bulb.ambient = m_bulb.color - glm::vec3(0.9);
      m_bulb.diffuse = m_bulb.color;
      m_bulb.specular = m_bulb.color;
      m_bulb.atten_constant = 1.0f;
      m_bulb.atten_linear = 0.09f;
      m_bulb.atten_quadratic = 0.032f;

      // // initializing flashlight
      m_flashlight.enabled = true;
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;



      m_v_arr.bind();
      m_v_buff.bind(GL_ARRAY_BUFFER);
      m_v_buff.set_data(GL_ARRAY_BUFFER, m_Vertices, GL_STATIC_DRAW);

      m_v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 0);
      m_v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 3 * sizeof(float));
      m_v_arr.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 6 * sizeof(float));

      m_v_arr.enable(0);
      m_v_arr.enable(1);
      m_v_arr.enable(2);
      
      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      // m_diffuse_map.Bind(0);
      // m_specular_map.Bind(1);
      
      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      //m_camera.SetCursorInvisible(); 
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(0.0f, 3.0f, 5.58f);
      //m_camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      
      //m_camera.pitch = 12.9f; 
      //m_camera.yaw = 50.83f; 

      VALIDATE_GL_(glEnable(GL_STENCIL_TEST));
      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      VALIDATE_GL_(glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE));
      
    }

    ~TestStencilTesting(){
      //VALIDATE_GL_(glDepthFunc(GL_LESS)); // restore default depth function
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      
      
      m_camera.OnOpenGLRender();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT));

      glm::mat4 view = m_camera.GetViewMatrix();
      // DisableGLErrorPrinting();
      // for (std::size_t i{}; i < m_cubes.size(); ++i)
      // { //cube 

      
      // m_shader_program.SetUniform1i("rendering_light_source", 0);
      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      m_shader_program.SetUniform1i("rendering_light_source", 0);

      m_shader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_shader_program.SetUniformMat4f("view", view);
      m_shader_program.SetUniformMat4f("projection", m_proj);

      //   //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
      //   //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
      //   //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        
      //   // setting materials
      //   m_shader_program.SetUniformVec3f("material.color", m_cubes[i].color);
      //   m_shader_program.SetUniform1f("material.specular_power", m_cubes[i].specular_power);
      //   m_shader_program.SetUniform1i("material.diffuse", 0); // texture slots
      //   m_shader_program.SetUniform1i("material.specular", 1); // texture slots

      //   // setting directional light
      m_shader_program.SetUniform1i("sun.enabled", m_sun.enabled);
        m_shader_program.SetUniformVec3f("sun.direction", glm::vec3(-1.f, 1.f, 3.f));
        m_shader_program.SetUniformVec3f("sun.ambient", glm::vec3(0.1f));
        m_shader_program.SetUniformVec3f("sun.diffuse", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.specular", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.color", glm::vec3(1.f));



      //   // setting point light
        m_shader_program.SetUniform1i("bulb.enabled", 0); // will be disabled for this scene
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

      //   // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;
        m_shader_program.SetUniform1i("flashlight.enabled", m_flashlight.enabled);

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));




      //   // setting camera
      m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

      //   // m_shader_program.SetUniform1f("light.atten_constant", 1.0f);
      //   // // m_shader_program.SetUniform1f("light.atten_linear", 0.09f);
      //   // // m_shader_program.SetUniform1f("light.atten_quadratic", 0.032f);
      //   // m_shader_program.SetUniform1f("light.atten_linear", 0.022f);
      //   // m_shader_program.SetUniform1f("light.atten_quadratic", 0.0019f);


        
      //   VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));
      m_outlineshader_program.SetIgnoreNonExistentUniform(true);  
      
      VALIDATE_GL_(glStencilMask(0x00));
      Plane.Draw(m_shader_program);

      VALIDATE_GL_(glStencilFunc(GL_ALWAYS, 1, 0xFF));
      VALIDATE_GL_(glStencilMask(0xFF));
      Container1.Draw(m_shader_program);
      Container2.Draw(m_shader_program);

      VALIDATE_GL_(glStencilFunc(GL_NOTEQUAL, 1, 0xFF));
      VALIDATE_GL_(glStencilMask(0x00));
      VALIDATE_GL_(glDisable(GL_DEPTH_TEST));
      // draw 2 scaled up containers
      m_outlineshader_program.Bind();
      m_outlineshader_program.SetUniformMat4f("model", glm::mat4(1.f));
      m_outlineshader_program.SetUniformMat4f("view", view);
      m_outlineshader_program.SetUniformMat4f("projection", m_proj);
      m_outlineshader_program.SetUniform1f("scaleFactor", 1.2f);
      
      m_outlineshader_program.SetUniformVec3f("AABBcenter", Container1.FindAABBcenter());
      Container1.Draw(m_outlineshader_program);

      m_outlineshader_program.SetUniformVec3f("AABBcenter", Container2.FindAABBcenter());
      Container2.Draw(m_outlineshader_program);

      VALIDATE_GL_(glStencilMask(0xFF));
      VALIDATE_GL_(glStencilFunc(GL_ALWAYS, 1, 0xFF));
      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      m_outlineshader_program.UnBind();
      
      m_shader_program.Bind();

      // }

      { // light 

        m_shader_program.Bind();
        m_shader_program.SetUniform1i("rendering_light_source", 1);
        m_shader_program.SetUniformMat4f("model", glm::mat4(0.f));
        m_shader_program.SetUniformMat4f("view", view);
        m_shader_program.SetUniformMat4f("projection", m_proj);
        //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
        //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
        //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        //m_shader_program.SetUniformVec3f("material.color", m_cube.color);
        //m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);

        m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
        
        m_v_arr.bind();
        VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));
        m_v_arr.Unbind();
      }

      



      // EnableGLErrorPrinting();
    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
      
      // flashlight on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_F, false)){
        m_flashlight.enabled = !m_flashlight.enabled;
      }
      
      // // bulb on/off control
      // if (ImGui::IsKeyPressed(ImGuiKey_B, false)){
      //   m_bulb.enabled = !m_bulb.enabled;
      // }

      // sun on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_U, false)){
        m_sun.enabled = !m_sun.enabled;
      }

    }

    void OnImGuiRender(){
      ImGui::Text("Press ESC to disable camera and control mouse cursor");
      ImGui::Text("Press F to toggle flashlight on/off");
      // ImGui::Text("Press G to toggle bulb on/off");
      ImGui::Text("Press U to toggle sun on/off");

      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();

      // STENCIL TESING TOGGLES

      // ImGui::Text("Stencil Testing Toggles :");
      // ImGui::Spacing();

      // if(ImGui::Button("StencilFunc: GL_ALWAYS")){
      //   VALIDATE_GL_(glDepthFunc(GL_ALWAYS));
      // } 
      // if(ImGui::Button("DepthFunc: GL_NEVER")){
      //   VALIDATE_GL_(glDepthFunc(GL_NEVER));
      // }
      // if(ImGui::Button("DepthFunc: GL_LESS")){
      //   VALIDATE_GL_(glDepthFunc(GL_LESS));
      // }
      // if(ImGui::Button("DepthFunc: GL_EQUAL")){
      //   VALIDATE_GL_(glDepthFunc(GL_EQUAL));
      // }
      // if(ImGui::Button("DepthFunc: GL_LEQUAL")){
      //   VALIDATE_GL_(glDepthFunc(GL_LEQUAL));
      // }
      // if(ImGui::Button("DepthFunc: GL_GREATER")){
      //   VALIDATE_GL_(glDepthFunc(GL_GREATER));
      // }
      // if(ImGui::Button("DepthFunc: GL_NOTEQUAL")){
      //   VALIDATE_GL_(glDepthFunc(GL_NOTEQUAL));
      // }
      // if(ImGui::Button("DepthFunc: GL_GEQUAL")){
      //   VALIDATE_GL_(glDepthFunc(GL_GEQUAL));
      // }

      // ImGui::Spacing();
      // ImGui::Spacing();
      // ImGui::Spacing();
      // ImGui::Spacing();
      
      // if(!visualize_depth_buffer && ImGui::Button("Visualize Depth Buffer")) 
      //   visualize_depth_buffer = true;
     
      // if(visualize_depth_buffer && ImGui::Button("Disable Depth Buffer Visualization"))
      //   visualize_depth_buffer = false;
        
      
      // if (visualize_depth_buffer) {
      //   if (!linearize_depth_buffer && ImGui::Button("Linearize Depth Buffer [near ---> far]"))
      //     linearize_depth_buffer = true;
        
      //   if (linearize_depth_buffer && ImGui::Button("Don't Linearize Depth Buffer [near ---> far]"))
      //     linearize_depth_buffer = false;  
      // }

     

      // m_shader_program.SetUniform1i("visualize_depth_buffer", static_cast<int>(visualize_depth_buffer));
      // m_shader_program.SetUniform1i("linearize_depth_buffer", static_cast<int>(linearize_depth_buffer));

    }

    
  };




  class TestBlending {
    int m_window_width{};
    int m_window_height{};
    GLFWwindow* m_window;
    Camera m_camera;
    std::array<float, 6*6*(6+2)> m_Vertices{ //xyz, normals, Texture_xy
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      1.0f, 1.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 0.0f, -1.0f,      0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, 0.0f, -1.0f,      0.0f, 0.0f,
     
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 0.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
      0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       1.0f, 1.0f,
     -0.5f, 0.5f,  0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, 0.0f, 1.0f,       0.0f, 0.0f,
    
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,     -1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,    -1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
     -0.5f, -0.5f, 0.5f,     -1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,      -1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, -0.5f,      1.0f, 0.0f, 0.0f,       1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     1.0f, 0.0f, 0.0f,       0.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      1.0f, 0.0f, 0.0f,       0.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       1.0f, 0.0f, 0.0f,       1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      1.0f, 1.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
      0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      1.0f, 0.0f,
     -0.5f, -0.5f, 0.5f,      0.0f, -1.0f, 0.0f,      0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f, 0.0f,      0.0f, 1.0f,
    
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f,
      0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       1.0f, 1.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
      0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       1.0f, 0.0f,
     -0.5f, 0.5f, 0.5f,       0.0f, 1.0f, 0.0f,       0.0f, 0.0f,
     -0.5f, 0.5f, -0.5f,      0.0f, 1.0f, 0.0f,       0.0f, 1.0f

    };
    
    
    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
      bool enabled;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
      bool enabled;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
      bool enabled;
    };

    enum class Model3d {
      None,
      Grass,
      Window
    };

    Model3d CurrentModel = Model3d::None;

    glm::mat4 m_proj;
    // std::vector<Material> m_cubes;

    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;

    glm::vec3 m_light_source_translation = glm::vec3(1.5f, 0.8f, -3.f);
    std::string m_VertexShaderSource;
    std::string m_FragmentShaderSource;

    bool visualize_depth_buffer = false;
    bool linearize_depth_buffer = false;

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
    ShaderFragment m_transparencyfragment_shader;
    
    
    ShaderProgram m_shader_program;
    ShaderProgram m_transparencyshader_program;


    VertexArray m_v_arr;
    VertexBuffer m_v_buff;
    
    Model Container1;
    Model Container2;
    Model Plane;
    Model Grass;
    Model TransparentWindows;
    Model Sphere;
    public:
    static constexpr std::string_view NameString{"Blending (transparency)"};
    
    TestBlending(GLFWwindow* window)
    : m_window(window),
      m_camera(window),
      
      m_vertex_shader("dependencies/test_Shaders/TestBlending/vertexshader.shader"),
      m_fragment_shader("dependencies/test_Shaders/TestBlending/fragmentshader.shader"),
      m_transparencyfragment_shader("dependencies/test_Shaders/TestBlending/transparency_fragmentshader.shader"),
      
      // m_outlinevertex_shader("dependencies/test_Shaders/TestBlending/outlinevertexshader.shader"),
      // m_outlinefragment_shader("dependencies/test_Shaders/TestBlending/outlinefragmentshader.shader"),

      m_shader_program(m_vertex_shader, m_fragment_shader),
      m_transparencyshader_program(m_vertex_shader, m_transparencyfragment_shader),

      // m_outlineshader_program(m_outlinevertex_shader, m_outlinefragment_shader),
      
      Container1("Assets/3D/Blending/Container1.obj"),
      Container2("Assets/3D/Blending/Container2.obj"),
      Plane("Assets/3D/Blending/Plane.obj"),
      Grass("Assets/3D/Blending/Grass.obj"),
      TransparentWindows("Assets/3D/Blending/Transparent_Windows.obj"),
      Sphere("Assets/3D/Blending/Sphere.obj")

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);


      //m_cube = Material(Material::Type::Neutral);
      
      // for (std::size_t i{}; i < m_cubes.size(); ++i){
      //   m_cubes[i] = Material(Material::Type::Neutral);
      //   m_cubes[i].pos =  cubePositions[i];
      //   m_cubes[i].mat_model = glm::translate(m_cubes[i].mat_model, m_cubes[i].pos);
      // }

      // // initializing sun
      m_sun.enabled = true;
      // m_sun.direction = glm::vec3(1.f, 1.f, -1.f);
      // m_sun.color = glm::vec3(255.f/255.f, 229.f/255.f, 200.f/255.f);
      // m_sun.ambient = m_sun.color - glm::vec3(0.7); // darken the ambient
      // m_sun.diffuse = m_sun.color;
      // m_sun.specular = m_sun.color;


      // initializing bulb
      m_bulb.enabled = true;
      m_bulb.pos = m_light_source_translation;      
      m_bulb.scale = glm::vec3(0.5f);
      m_bulb.mat_model = glm::mat4(1);
      m_bulb.mat_model = glm::translate(m_bulb.mat_model, m_bulb.pos);
      m_bulb.mat_model = glm::scale(m_bulb.mat_model, m_bulb.scale);
      m_bulb.color = glm::vec3(1.0f);
      m_bulb.ambient = m_bulb.color - glm::vec3(0.9);
      m_bulb.diffuse = m_bulb.color;
      m_bulb.specular = m_bulb.color;
      m_bulb.atten_constant = 1.0f;
      m_bulb.atten_linear = 0.09f;
      m_bulb.atten_quadratic = 0.032f;

      // // initializing flashlight
      m_flashlight.enabled = true;
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;



      m_v_arr.bind();
      m_v_buff.bind(GL_ARRAY_BUFFER);
      m_v_buff.set_data(GL_ARRAY_BUFFER, m_Vertices, GL_STATIC_DRAW);

      m_v_arr.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 0);
      m_v_arr.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 3 * sizeof(float));
      m_v_arr.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) *  8, 6 * sizeof(float));

      m_v_arr.enable(0);
      m_v_arr.enable(1);
      m_v_arr.enable(2);
      
      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      // m_diffuse_map.Bind(0);
      // m_specular_map.Bind(1);
      
      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      //m_camera.SetCursorInvisible(); 
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(0.0f, 3.0f, 5.58f);
      //m_camera.cameraPos = glm::vec3(-2.55f, -1.30f, -5.58f);
      
      //m_camera.pitch = 12.9f; 
      //m_camera.yaw = 50.83f; 

      // VALIDATE_GL_(glEnable(GL_STENCIL_TEST));
      // VALIDATE_GL_(glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE));

      VALIDATE_GL_(glEnable(GL_BLEND));
      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      VALIDATE_GL_(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));
      
    }

    ~TestBlending(){
      //VALIDATE_GL_(glDepthFunc(GL_LESS)); // restore default depth function
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      
      
      m_camera.OnOpenGLRender();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT));

      glm::mat4 view = m_camera.GetViewMatrix();
      // DisableGLErrorPrinting();
      // for (std::size_t i{}; i < m_cubes.size(); ++i)
      // { //cube 

      
      // m_shader_program.SetUniform1i("rendering_light_source", 0);
      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      m_transparencyshader_program.SetIgnoreNonExistentUniform(true);
      m_shader_program.SetUniform1i("rendering_light_source", 0);

      m_shader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_shader_program.SetUniformMat4f("view", view);
      m_shader_program.SetUniformMat4f("projection", m_proj);

      //   //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
      //   //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
      //   //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
        
      //   // setting materials
      //   m_shader_program.SetUniformVec3f("material.color", m_cubes[i].color);
      //   m_shader_program.SetUniform1f("material.specular_power", m_cubes[i].specular_power);
      //   m_shader_program.SetUniform1i("material.diffuse", 0); // texture slots
      //   m_shader_program.SetUniform1i("material.specular", 1); // texture slots

      //   // setting directional light
      m_shader_program.SetUniform1i("sun.enabled", m_sun.enabled);
        m_shader_program.SetUniformVec3f("sun.direction", glm::vec3(-1.f, 1.f, 3.f));
        m_shader_program.SetUniformVec3f("sun.ambient", glm::vec3(0.1f));
        m_shader_program.SetUniformVec3f("sun.diffuse", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.specular", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.color", glm::vec3(1.f));



      //   // setting point light
        m_shader_program.SetUniform1i("bulb.enabled", 0); // will be disabled for this scene
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

      //   // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;
        m_shader_program.SetUniform1i("flashlight.enabled", m_flashlight.enabled);

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));




      //   // setting camera
      m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

      //   // m_shader_program.SetUniform1f("light.atten_constant", 1.0f);
      //   // // m_shader_program.SetUniform1f("light.atten_linear", 0.09f);
      //   // // m_shader_program.SetUniform1f("light.atten_quadratic", 0.032f);
      //   // m_shader_program.SetUniform1f("light.atten_linear", 0.022f);
      //   // m_shader_program.SetUniform1f("light.atten_quadratic", 0.0019f);


        
      //   VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));
      // m_outlineshader_program.SetIgnoreNonExistentUniform(true);  
      
      // VALIDATE_GL_(glStencilMask(0x00));
      Plane.Draw(m_shader_program);

      // VALIDATE_GL_(glStencilFunc(GL_ALWAYS, 1, 0xFF));
      // VALIDATE_GL_(glStencilMask(0xFF));
      
      switch (CurrentModel) {

        case Model3d::Window:
          Sphere.Draw(m_shader_program);
          m_shader_program.UnBind();
          m_transparencyshader_program.Bind();

          m_transparencyshader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
          m_transparencyshader_program.SetUniformMat4f("view", view);
          m_transparencyshader_program.SetUniformMat4f("projection", m_proj);

          TransparentWindows.DrawTransparent(m_shader_program);
          m_transparencyshader_program.UnBind();
          m_shader_program.Bind();
        break;

        
        case Model3d::Grass:
          
          m_shader_program.SetUniform1i("alpha_discard", static_cast<int>(true));
          Grass.Draw(m_shader_program);
        break;

        
        default:
        
        break;
      }


      // VALIDATE_GL_(glStencilFunc(GL_NOTEQUAL, 1, 0xFF));
      // VALIDATE_GL_(glStencilMask(0x00));
      // VALIDATE_GL_(glDisable(GL_DEPTH_TEST));
      // // draw 2 scaled up containers
      // m_outlineshader_program.Bind();
      // m_outlineshader_program.SetUniformMat4f("model", glm::mat4(1.f));
      // m_outlineshader_program.SetUniformMat4f("view", view);
      // m_outlineshader_program.SetUniformMat4f("projection", m_proj);
      // m_outlineshader_program.SetUniform1f("scaleFactor", 1.2f);
      
      // m_outlineshader_program.SetUniformVec3f("AABBcenter", Container1.FindAABBcenter());
      // Container1.Draw(m_outlineshader_program);

      // m_outlineshader_program.SetUniformVec3f("AABBcenter", Container2.FindAABBcenter());
      // Container2.Draw(m_outlineshader_program);

      // VALIDATE_GL_(glStencilMask(0xFF));
      // VALIDATE_GL_(glStencilFunc(GL_ALWAYS, 1, 0xFF));
      // VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      // m_outlineshader_program.UnBind();
      
      // m_shader_program.Bind();

      // }

      // { // light 

      //   m_shader_program.Bind();
      //   m_shader_program.SetUniform1i("rendering_light_source", 1);
      //   m_shader_program.SetUniformMat4f("model", glm::mat4(0.f));
      //   m_shader_program.SetUniformMat4f("view", view);
      //   m_shader_program.SetUniformMat4f("projection", m_proj);
      //   //m_shader_program.SetUniformVec3f("material.ambient", m_cube.ambient);
      //   //m_shader_program.SetUniformVec3f("material.diffuse", m_cube.diffuse);
      //   //m_shader_program.SetUniformVec3f("material.specular", m_cube.specular);
      //   //m_shader_program.SetUniformVec3f("material.color", m_cube.color);
      //   //m_shader_program.SetUniform1f("material.specular_power", m_cube.specular_power);

      //   m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
      //   m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);

      //   m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
        
      //   m_v_arr.bind();
      //   VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_Vertices.size() / 8));
      //   m_v_arr.Unbind();
      // }

      



      // EnableGLErrorPrinting();
    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
      
      // flashlight on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_F, false)){
        m_flashlight.enabled = !m_flashlight.enabled;
      }
      
      // // bulb on/off control
      // if (ImGui::IsKeyPressed(ImGuiKey_B, false)){
      //   m_bulb.enabled = !m_bulb.enabled;
      // }

      // sun on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_U, false)){
        m_sun.enabled = !m_sun.enabled;
      }

    }

    void OnImGuiRender(){
      ImGui::Text("Press ESC to disable camera and control mouse cursor");
      ImGui::Text("Press F to toggle flashlight on/off");
      // ImGui::Text("Press G to toggle bulb on/off");
      ImGui::Text("Press U to toggle sun on/off");

      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();

      ImGui::Text("3D Models:");

      if(ImGui::Button("Grass")){
        CurrentModel = Model3d::Grass;
      }
      if(ImGui::Button("Window")){
        CurrentModel = Model3d::Window;
      }
      // STENCIL TESING TOGGLES

      // ImGui::Text("Stencil Testing Toggles :");
      // ImGui::Spacing();

      // if(ImGui::Button("StencilFunc: GL_ALWAYS")){
      //   VALIDATE_GL_(glDepthFunc(GL_ALWAYS));
      // } 
      // if(ImGui::Button("DepthFunc: GL_NEVER")){
      //   VALIDATE_GL_(glDepthFunc(GL_NEVER));
      // }
      // if(ImGui::Button("DepthFunc: GL_LESS")){
      //   VALIDATE_GL_(glDepthFunc(GL_LESS));
      // }
      // if(ImGui::Button("DepthFunc: GL_EQUAL")){
      //   VALIDATE_GL_(glDepthFunc(GL_EQUAL));
      // }
      // if(ImGui::Button("DepthFunc: GL_LEQUAL")){
      //   VALIDATE_GL_(glDepthFunc(GL_LEQUAL));
      // }
      // if(ImGui::Button("DepthFunc: GL_GREATER")){
      //   VALIDATE_GL_(glDepthFunc(GL_GREATER));
      // }
      // if(ImGui::Button("DepthFunc: GL_NOTEQUAL")){
      //   VALIDATE_GL_(glDepthFunc(GL_NOTEQUAL));
      // }
      // if(ImGui::Button("DepthFunc: GL_GEQUAL")){
      //   VALIDATE_GL_(glDepthFunc(GL_GEQUAL));
      // }

      // ImGui::Spacing();
      // ImGui::Spacing();
      // ImGui::Spacing();
      // ImGui::Spacing();
      
      // if(!visualize_depth_buffer && ImGui::Button("Visualize Depth Buffer")) 
      //   visualize_depth_buffer = true;
     
      // if(visualize_depth_buffer && ImGui::Button("Disable Depth Buffer Visualization"))
      //   visualize_depth_buffer = false;
        
      
      // if (visualize_depth_buffer) {
      //   if (!linearize_depth_buffer && ImGui::Button("Linearize Depth Buffer [near ---> far]"))
      //     linearize_depth_buffer = true;
        
      //   if (linearize_depth_buffer && ImGui::Button("Don't Linearize Depth Buffer [near ---> far]"))
      //     linearize_depth_buffer = false;  
      // }

     

      // m_shader_program.SetUniform1i("visualize_depth_buffer", static_cast<int>(visualize_depth_buffer));
      // m_shader_program.SetUniform1i("linearize_depth_buffer", static_cast<int>(linearize_depth_buffer));

    }

    
  };




  class TestBlendingWBOIT {
    int m_window_width{};
    int m_window_height{};
    GLFWwindow* m_window;
    Camera m_camera;
    
    std::array<float, 4*6> m_NormalizedScreenSpace {
      // screen x,y  |  tex x,y 
      -1.0f,  1.0f,    0.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f,  1.0f,    1.0f, 1.0f,

       1.0f,  1.0f,    1.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f, -1.0f,    1.0f, 0.0f,
    };

    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
      bool enabled;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
      bool enabled;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
      bool enabled;
    };

    enum class Model3d {
      None,
      Grass,
      Window
    };

    Model3d CurrentModel = Model3d::None;

    glm::mat4 m_proj;
    
    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;
     
    ShaderProgram m_shader_program;

    Model Container1;
    Model Container2;
    Model Plane;
    Model Grass;
    Model TransparentWindows;
    Model Sphere;

    FrameBuffer m_accumFB; // accumulation framebuffer
    FrameBuffer m_OpaqueFB; // opaue rendering framebuffer

    Texture m_accumColorContributionAndAlphaTX; // will accumulate both color contibution and alpha
    Texture m_accumAlphaRevelageTX; // will accumulate the alpha revelage [Currently 4 channels, will optimize to 1 channel later]
    Texture m_OpaqueSceneTX; // the normal opaque scene into a texture
    Texture m_OpaqueDepthStencilTX; // will store the depth and stencil buffer for opaque rendering, will also be used for transparent rending

    ShaderProgram m_accumContributionColorAndAlpha_ShaderProgram;
    ShaderProgram m_accumAlphaRevelage_ShaderProgram;

    VertexArray m_ScreenSpaceVA;
    VertexBuffer m_ScreenSpaceVB;
    
    ShaderProgram m_WBOIT_ShaderProgram;
    ShaderProgram m_Blit_ShaderProgram;



    public:
    static constexpr std::string_view NameString{"Blending (Weighted Blended Order Independent Transparency)"};
    
    TestBlendingWBOIT(GLFWwindow* window)
    : m_window(window),
      m_camera(window),
      
      m_shader_program("dependencies/test_Shaders/TestBlendingWBOIT/vertexshader.shader", 
                      "dependencies/test_Shaders/TestBlendingWBOIT/fragmentshader.shader"),
      

      m_accumContributionColorAndAlpha_ShaderProgram("dependencies/test_Shaders/TestBlendingWBOIT/accum_vertexshader.shader",
                                                     "dependencies/test_Shaders/TestBlendingWBOIT/accumColorContributionAndAlpha_fragmentshader.shader"),
      
      
      m_accumAlphaRevelage_ShaderProgram("dependencies/test_Shaders/TestBlendingWBOIT/accum_vertexshader.shader",
                                         "dependencies/test_Shaders/TestBlendingWBOIT/accumAlphaRevelage_fragmentshader.shader"),


      m_WBOIT_ShaderProgram("dependencies/test_Shaders/TestBlendingWBOIT/ScreenSpaceVS.shader", 
                            "dependencies/test_Shaders/TestBlendingWBOIT/WBOIT_FS.shader"),

      m_Blit_ShaderProgram("dependencies/test_Shaders/TestBlendingWBOIT/ScreenSpaceVS.shader",
                                    "dependencies/test_Shaders/TestBlendingWBOIT/ScreenSpaceFS.shader"),

      Container1("Assets/3D/Blending/Container1.obj"),
      Container2("Assets/3D/Blending/Container2.obj"),
      Plane("Assets/3D/Blending/Plane.obj"),
      Grass("Assets/3D/Blending/Grass.obj"),
      TransparentWindows("Assets/3D/Blending/Transparent_Windows.obj"),
      Sphere("Assets/3D/Blending/Sphere.obj")

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);

      // allocationg storage for the respective texture buffers
      m_OpaqueDepthStencilTX.Bind();
      m_OpaqueDepthStencilTX.AllocateOnlyStorage_DEPTH24STENCIL8(m_window_width, m_window_height);
      m_OpaqueDepthStencilTX.UnBind();

      m_OpaqueSceneTX.Bind();
      m_OpaqueSceneTX.AllocateOnlyStorage(m_window_width, m_window_height);
      m_OpaqueSceneTX.UnBind();

      m_accumColorContributionAndAlphaTX.Bind();
      m_accumColorContributionAndAlphaTX.AllocateOnlyStorage_RGBA16F(m_window_width, m_window_height);
      m_accumColorContributionAndAlphaTX.UnBind();

      m_accumAlphaRevelageTX.Bind();
      m_accumAlphaRevelageTX.AllocateOnlyStorage_RGBA16F(m_window_width, m_window_height);
      m_accumAlphaRevelageTX.UnBind();


      
      // framebuffer for opaque rendering
      m_OpaqueFB.Bind();

      // attaching the opaque scene color attachment to the opaque fbo
      VALIDATE_GL_(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_OpaqueSceneTX.GetId(), 0));

      // attaching the depth stencil attachment to the opaque fbo
      VALIDATE_GL_(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, m_OpaqueDepthStencilTX.GetId(), 0));

      // check if framebuffer is complete:
        if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
          std::cout << "ERROR::FRAMEBUFFER(m_OpaqueFB):: FrameBuffer imcomplete, inspect code" << std::endl;
        }

      m_OpaqueFB.UnBind();
      
      
      // framebuffer for accumulation:
      m_accumFB.Bind();

      // attaching the color and alpha accumulation texture to framebuffer as a color attachment
      VALIDATE_GL_(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_accumColorContributionAndAlphaTX.GetId(), 0));

      //attaching the alpha revelage accumulation texture to the framebuffer object as a color attachment
      VALIDATE_GL_(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, m_accumAlphaRevelageTX.GetId(), 0));
      
      // attaching the depth stencil attachment to the accumultion fbo (same used by opaque fbo)
      VALIDATE_GL_(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, m_OpaqueDepthStencilTX.GetId(), 0));


      // configuring the drawbuffers for multiple render targets
      GLenum attachments[] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1 };
      VALIDATE_GL_(glDrawBuffers(2, attachments));

      // check if framebuffer is complete:
        if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
          std::cout << "ERROR::FRAMEBUFFER(m_accumFB):: FrameBuffer imcomplete, inspect code" << std::endl;
        }

      m_accumFB.UnBind();

      // enable blending to actually accumulate
      VALIDATE_GL_(glEnable(GL_BLEND));


      
      m_ScreenSpaceVA.bind();
      m_ScreenSpaceVB.bind(GL_ARRAY_BUFFER);
      m_ScreenSpaceVB.set_data(GL_ARRAY_BUFFER, m_NormalizedScreenSpace, GL_STATIC_DRAW);
      
      m_ScreenSpaceVA.push_arrtib_pointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)* 0);
      m_ScreenSpaceVA.push_arrtib_pointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)* 2);

      m_ScreenSpaceVA.enable(0);
      m_ScreenSpaceVA.enable(1);
      
      m_ScreenSpaceVA.Unbind();


      // // initializing sun
      m_sun.enabled = true;


      // // initializing flashlight
      m_flashlight.enabled = true;
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;


      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      // m_diffuse_map.Bind(0);
      // m_specular_map.Bind(1);
      
      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      //m_camera.SetCursorInvisible(); 
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(0.0f, 3.0f, 5.58f);

      VALIDATE_GL_(glEnable(GL_BLEND));
      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      VALIDATE_GL_(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));
      
    }

    ~TestBlendingWBOIT(){
      //VALIDATE_GL_(glDepthFunc(GL_LESS)); // restore default depth function
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      
      // restore blending
      DEFAULT_GL_BLENDING_
      
      m_camera.OnOpenGLRender();
      

      glm::mat4 view = m_camera.GetViewMatrix();

      m_shader_program.Bind();
      m_shader_program.SetIgnoreNonExistentUniform(true);
      m_shader_program.SetUniform1i("rendering_light_source", 0);

      m_shader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_shader_program.SetUniformMat4f("view", view);
      m_shader_program.SetUniformMat4f("projection", m_proj);

      //   // setting directional light
      m_shader_program.SetUniform1i("sun.enabled", m_sun.enabled);
        m_shader_program.SetUniformVec3f("sun.direction", glm::vec3(-1.f, 1.f, 3.f));
        m_shader_program.SetUniformVec3f("sun.ambient", glm::vec3(0.1f));
        m_shader_program.SetUniformVec3f("sun.diffuse", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.specular", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.color", glm::vec3(1.f));



      //   // setting point light
        m_shader_program.SetUniform1i("bulb.enabled", 0); // will be disabled for this scene
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

      //   // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;
        m_shader_program.SetUniform1i("flashlight.enabled", m_flashlight.enabled);

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));




      //   // setting camera
      m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

        
      // drawing opaque scenes
      m_OpaqueFB.Bind();

      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 1.0f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT));
      Plane.Draw(m_shader_program);
      m_shader_program.SetUniform1i("alpha_discard", 1);
      Grass.Draw(m_shader_program);
      m_shader_program.SetUniform1i("alpha_discard", 0);
      Sphere.Draw(m_shader_program);
      //TransparentWindows.DrawTransparent(m_shader_program);
      
      m_shader_program.UnBind();
      m_OpaqueFB.UnBind();



      // now we need to draw the transparent objects on the accumulation framebuffer
      m_accumFB.Bind();
      //m_accumFB.UnBind(); // forcing draw on the default frambuffer
    
      GLfloat accumContributionAndAlphaClear[] = {0.0f, 0.0f, 0.0f, 0.0f};
      GLfloat accumAlphaRevelageClear[] = {0.0f, 0.0f, 0.0f, 1.0f};

      VALIDATE_GL_(glClearBufferfv(GL_COLOR, 0, accumContributionAndAlphaClear));
      VALIDATE_GL_(glClearBufferfv(GL_COLOR, 1, accumAlphaRevelageClear));
      
      // rendering pass 1 CONFIG
      m_accumContributionColorAndAlpha_ShaderProgram.Bind();
      
      m_accumContributionColorAndAlpha_ShaderProgram.SetIgnoreNonExistentUniform(true);
      m_accumContributionColorAndAlpha_ShaderProgram.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_accumContributionColorAndAlpha_ShaderProgram.SetUniformMat4f("view", view);
      m_accumContributionColorAndAlpha_ShaderProgram.SetUniformMat4f("projection", m_proj);
      
      // rendering pass 1, accumulation of color contibution and alpha
      // additive blending: ...
      //

      VALIDATE_GL_(glBlendEquationSeparate(GL_FUNC_ADD, GL_FUNC_ADD));
      VALIDATE_GL_(glBlendFuncSeparate(GL_ONE, GL_ONE, GL_ONE, GL_ONE));
      
      TransparentWindows.DrawTransparent(m_accumContributionColorAndAlpha_ShaderProgram);
      

      m_accumContributionColorAndAlpha_ShaderProgram.UnBind();



      // rendering pass 2 CONFIG
      m_accumAlphaRevelage_ShaderProgram.Bind();

      m_accumAlphaRevelage_ShaderProgram.SetIgnoreNonExistentUniform(true);
      m_accumAlphaRevelage_ShaderProgram.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_accumAlphaRevelage_ShaderProgram.SetUniformMat4f("view", view);
      m_accumAlphaRevelage_ShaderProgram.SetUniformMat4f("projection", m_proj);
      
      
      // rendering pass 2, accumulation of alpha revelage
      // multiplicative blending: ...
      //
      VALIDATE_GL_(glBlendEquation(GL_FUNC_ADD));
      VALIDATE_GL_(glBlendFunc(GL_ZERO, GL_ONE_MINUS_SRC_ALPHA));
      TransparentWindows.DrawTransparent(m_accumAlphaRevelage_ShaderProgram);

      
      m_accumAlphaRevelage_ShaderProgram.UnBind();
      // accumulation step done
      // bind the screen framebuffer
      m_accumFB.UnBind();

      // drawing opaque scene to screen
      DEFAULT_GL_BLENDING_

      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 1.0f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT));

      m_Blit_ShaderProgram.Bind();
      m_OpaqueSceneTX.Bind();
      m_Blit_ShaderProgram.SetUniform1i("sourcetexture", 0);

      m_ScreenSpaceVA.bind();
      VALIDATE_GL_(glDisable(GL_DEPTH_TEST));
      VALIDATE_GL_(glDisable(GL_BLEND));

      VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_NormalizedScreenSpace.size() / 4));
      
      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      VALIDATE_GL_(glEnable(GL_BLEND));
      m_ScreenSpaceVA.Unbind();

      m_OpaqueSceneTX.UnBind();
      m_Blit_ShaderProgram.UnBind();


      // restore blending

      VALIDATE_GL_(glBlendEquation(GL_FUNC_ADD));
      VALIDATE_GL_(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

      // now we need to sample the accumulated values and perform WBOIT equation on it to produce a final transparent color for the pixel
 
      m_WBOIT_ShaderProgram.Bind();
      m_WBOIT_ShaderProgram.SetIgnoreNonExistentUniform(true);
      
      m_accumColorContributionAndAlphaTX.Bind(0);
      m_accumAlphaRevelageTX.Bind(1);

      m_WBOIT_ShaderProgram.SetUniform1i("accumColorContributionAndAlpha", 0);
      m_WBOIT_ShaderProgram.SetUniform1i("accumAlphaRevelage", 1);
      
      m_ScreenSpaceVA.bind();
      VALIDATE_GL_(glDisable(GL_DEPTH_TEST));
      
      // VALIDATE_GL_(glDisable(GL_BLEND)); // temp
      
      VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_NormalizedScreenSpace.size() / 4));
      
      // VALIDATE_GL_(glEnable(GL_BLEND)); // temp


      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      m_ScreenSpaceVA.Unbind();

      m_accumColorContributionAndAlphaTX.UnBind();
      m_accumAlphaRevelageTX.UnBind();

      m_WBOIT_ShaderProgram.UnBind();


      // All done. WBOIT shall work now

    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
      
      // flashlight on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_F, false)){
        m_flashlight.enabled = !m_flashlight.enabled;
      }
      
      // sun on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_U, false)){
        m_sun.enabled = !m_sun.enabled;
      }

    }

    void OnImGuiRender(){
      ImGui::Text("Press ESC to disable camera and control mouse cursor");
      ImGui::Text("Press F to toggle flashlight on/off");
      // ImGui::Text("Press G to toggle bulb on/off");
      ImGui::Text("Press U to toggle sun on/off");

      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();

      // ImGui::Text("3D Models:");

      // if(ImGui::Button("Grass")){
      //   CurrentModel = Model3d::Grass;
      // }
      // if(ImGui::Button("Window")){
      //   CurrentModel = Model3d::Window;
      // }
    }

    
  };



  
  class TestPostProcessing {
    int m_window_width{};
    int m_window_height{};
    GLFWwindow* m_window;
    Camera m_camera;
       
    std::array<float, 4*6> m_NormalizedScreenSpace {
      // screen x,y  |  tex x,y 
      -1.0f,  1.0f,    0.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f,  1.0f,    1.0f, 1.0f,

       1.0f,  1.0f,    1.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f, -1.0f,    1.0f, 0.0f,
    };

    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
      bool enabled;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
      bool enabled;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
      bool enabled;
    };

    enum class PostProcessMode{
      None = 0, 
      Inversion = 1, 
      Grayscale = 2, 
      Kernel = 3, 
      Blur = 4, 
      EdgeDetection = 5
    };

    PostProcessMode m_PostProcessMode = PostProcessMode::None; 

    glm::mat4 m_proj;


    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
        
    ShaderProgram m_shader_program;
    
    Model Container1;
    Model Container2;
    Model Plane;
    Model Grass;
    Model Sphere;

    FrameBuffer m_PostProcessFrameBuffer;
    Texture m_PostProcessTexture;
    RenderBuffer m_PostProcessRenderBuffer; 

    VertexBuffer m_ScreenSpaceVB;
    VertexArray m_ScreenSpaceVA;

    ShaderVertex m_PostProcessVertexShader;
    ShaderFragment m_PostProcessFragmentShader;

    ShaderProgram m_PostProcessShaderProgram;

    public:
    static constexpr std::string_view NameString{"Post Processing"};
    
    TestPostProcessing(GLFWwindow* window)
    : m_window(window),
      m_camera(window),
      
      m_vertex_shader("dependencies/test_Shaders/TestPostProcessing/vertexshader.shader"),
      m_fragment_shader("dependencies/test_Shaders/TestPostProcessing/fragmentshader.shader"),
    
      m_shader_program(m_vertex_shader, m_fragment_shader),

      m_PostProcessVertexShader("dependencies/test_Shaders/TestPostProcessing/PostProcessVertexShader.shader"),
      m_PostProcessFragmentShader("dependencies/test_Shaders/TestPostProcessing/PostProcessFragmentShader.shader"),

      m_PostProcessShaderProgram(m_PostProcessVertexShader, m_PostProcessFragmentShader),
      
      Container1("Assets/3D/TestPostProcessing/Container1.obj"),
      Container2("Assets/3D/TestPostProcessing/Container2.obj"),
      Plane("Assets/3D/TestPostProcessing/Plane.obj"),
      Grass("Assets/3D/TestPostProcessing/Grass.obj"),
      Sphere("Assets/3D/TestPostProcessing/Sphere.obj")

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);

      m_sun.enabled = true;

      // COMMENTS ARE ONLY FOR MY UNDERSTANDING, as i am currently learing this

      //FrameBuffer configuration

      m_PostProcessFrameBuffer.Bind(); // bind the custom framebuffer
      
      m_PostProcessTexture.Bind();
      m_PostProcessTexture.AllocateOnlyStorage(m_window_width, m_window_height); // allocate gpu storage for a texture of size of (m_window_width * m_window_height)
      m_PostProcessTexture.UnBind();
      
      m_PostProcessRenderBuffer.Bind();
      m_PostProcessRenderBuffer.AllocateOnlyStorage(m_window_width, m_window_height, GL_DEPTH24_STENCIL8);
      m_PostProcessRenderBuffer.UnBind();

      // attaching the texture to framebuffer as a color attachment
      VALIDATE_GL_(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_PostProcessTexture.GetId(), 0));

      //attaching the renderbuffer to the framebuffer object as a depth stencil attachment
      VALIDATE_GL_(glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_PostProcessRenderBuffer.GetId()));

      // check if framebuffer is complete:
        if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
          std::cout << "ERROR::FRAMEBUFFER:: FrameBuffer imcomplete, inspect code" << std::endl;
        }

      m_PostProcessFrameBuffer.UnBind(); // unbind the custom framebuffer;

      m_ScreenSpaceVA.bind();

      m_ScreenSpaceVB.bind(GL_ARRAY_BUFFER);
      m_ScreenSpaceVB.set_data(GL_ARRAY_BUFFER, m_NormalizedScreenSpace, GL_STATIC_DRAW);

      m_ScreenSpaceVA.push_arrtib_pointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)*0);
      m_ScreenSpaceVA.push_arrtib_pointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)*2);

      m_ScreenSpaceVA.enable(0);
      m_ScreenSpaceVA.enable(1);



      // // initializing flashlight
      m_flashlight.enabled = true;
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;

      m_shader_program.SetIgnoreNonExistentUniform(true);

      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      //m_camera.SetCursorInvisible(); 
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(0.0f, 3.0f, 5.58f);

      // VALIDATE_GL_(glEnable(GL_BLEND));
      // VALIDATE_GL_(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      
    }

    ~TestPostProcessing(){
      //VALIDATE_GL_(glDepthFunc(GL_LESS)); // restore default depth function
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      
      
      m_camera.OnOpenGLRender();

      glm::mat4 view = m_camera.GetViewMatrix();
      

      m_shader_program.Bind();

      m_shader_program.SetUniform1i("rendering_light_source", 0);

      m_shader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_shader_program.SetUniformMat4f("view", view);
      m_shader_program.SetUniformMat4f("projection", m_proj);

      //   // setting directional light
      m_shader_program.SetUniform1i("sun.enabled", m_sun.enabled);
        m_shader_program.SetUniformVec3f("sun.direction", glm::vec3(-1.f, 1.f, 3.f));
        m_shader_program.SetUniformVec3f("sun.ambient", glm::vec3(0.1f));
        m_shader_program.SetUniformVec3f("sun.diffuse", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.specular", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.color", glm::vec3(1.f));

      //   // setting point light
        m_shader_program.SetUniform1i("bulb.enabled", 0); // will be disabled for this scene
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

      //   // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;
        m_shader_program.SetUniform1i("flashlight.enabled", m_flashlight.enabled);

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));




      //   // setting camera
      m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
      
      //alplha discard is enabled
      m_shader_program.SetUniform1i("alpha_discard", static_cast<int>(true));
      
      // rendering to the custom framebuffer PASS 1
      m_PostProcessFrameBuffer.Bind();
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT));

      Plane.Draw(m_shader_program);
      
      Container1.Draw(m_shader_program);
      Container2.Draw(m_shader_program);
      Sphere.Draw(m_shader_program);
      
      Grass.Draw(m_shader_program);

      // rendering to the screen PASS 2
      m_PostProcessFrameBuffer.UnBind();
      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 0.1f));      
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT));

      


      m_PostProcessShaderProgram.Bind();
      m_PostProcessTexture.Bind(0);

      m_PostProcessShaderProgram.SetUniform1i("screentexture", 0);
      m_PostProcessShaderProgram.SetUniform1i("PostProcessMode", static_cast<int>(m_PostProcessMode));
      m_ScreenSpaceVA.bind();
      VALIDATE_GL_(glDisable(GL_DEPTH_TEST));
      VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_NormalizedScreenSpace.size() / 4));
      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      m_ScreenSpaceVA.Unbind();
      
      m_PostProcessTexture.UnBind();
      
      m_PostProcessShaderProgram.UnBind();



    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
      
      // flashlight on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_F, false)){
        m_flashlight.enabled = !m_flashlight.enabled;
      }

      // sun on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_U, false)){
        m_sun.enabled = !m_sun.enabled;
      }

    }

    void OnImGuiRender(){
      ImGui::Text("Press ESC to disable camera and control mouse cursor");
      ImGui::Text("Press F to toggle flashlight on/off");
      // ImGui::Text("Press G to toggle bulb on/off");
      ImGui::Text("Press U to toggle sun on/off");

      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();


      ImGui::Text("Select a Post Processing mode :");

      ImGui::Spacing();
      
      if(ImGui::Button("None / Original")) {
        m_PostProcessMode = PostProcessMode::None;
      }
      if(ImGui::Button("Negative / Inversion")) {
        m_PostProcessMode = PostProcessMode::Inversion;
      }
      if(ImGui::Button("Grayscale")) {
        m_PostProcessMode = PostProcessMode::Grayscale;
      }
      if(ImGui::Button("Kernel")) {
        m_PostProcessMode = PostProcessMode::Kernel;
      }
      if(ImGui::Button("Blur")) {
        m_PostProcessMode = PostProcessMode::Blur;
      }
      if(ImGui::Button("Edge Detection")) {
        m_PostProcessMode = PostProcessMode::EdgeDetection;
      }



    }

    
  };



  class TestSkyBox {
    int m_window_width{};
    int m_window_height{};
    GLFWwindow* m_window;
    Camera m_camera;
       
    std::array<float, 4*6> m_NormalizedScreenSpace {
      // screen x,y  |  tex x,y 
      -1.0f,  1.0f,    0.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f,  1.0f,    1.0f, 1.0f,

       1.0f,  1.0f,    1.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f, -1.0f,    1.0f, 0.0f,
    };

    std::array<float, 3*6*6> m_NormalizedCube {
       
        // front
      -0.5f,  0.5f, 0.5f,
      -0.5f, -0.5f, 0.5f,
       0.5f,  0.5f, 0.5f,
          
       0.5f,  0.5f, 0.5f,
      -0.5f, -0.5f, 0.5f,
       0.5f, -0.5f, 0.5f,
          
      // back
          
      -0.5f,  0.5f, -0.5f,
       0.5f,  0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
          
       0.5f,  0.5f, -0.5f,
       0.5f, -0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
      // left
          
      -0.5f,  0.5f,  0.5f,
      -0.5f,  0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
      -0.5f,  0.5f,  0.5f,
      -0.5f, -0.5f, -0.5f,
      -0.5f, -0.5f,  0.5f,
          
          
      //right
          
       0.5f,  0.5f,  0.5f,
       0.5f, -0.5f, -0.5f,
       0.5f,  0.5f, -0.5f,
          
          
       0.5f,  0.5f,  0.5f,
       0.5f, -0.5f,  0.5f,
       0.5f, -0.5f, -0.5f,
          
          
      //up
          
       -0.5f, 0.5f,  0.5f,
        0.5f, 0.5f, -0.5f,
       -0.5f, 0.5f, -0.5f,
          
       -0.5f, 0.5f,  0.5f,
        0.5f, 0.5f,  0.5f,
        0.5f, 0.5f, -0.5f,
          
          
      //down
          
          
       -0.5f, -0.5f,  0.5f,
       -0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
          
          
       -0.5f, -0.5f,  0.5f,
        0.5f, -0.5f,  0.5f,
        0.5f, -0.5f, -0.5f,

    };

    
    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
      bool enabled;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
      bool enabled;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
      bool enabled;
    };

    enum class PostProcessMode{
      None = 0, 
      Inversion = 1, 
      Grayscale = 2, 
      Kernel = 3, 
      Blur = 4, 
      EdgeDetection = 5
    };

    PostProcessMode m_PostProcessMode = PostProcessMode::None; 

    glm::mat4 m_proj;


    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
        
    ShaderProgram m_shader_program;
    
    Model Container1;
    Model Container2;
    Model Plane;
    Model Grass;
    Model Sphere;

    FrameBuffer m_PostProcessFrameBuffer;
    Texture m_PostProcessTexture;
    RenderBuffer m_PostProcessRenderBuffer; 

    VertexBuffer m_ScreenSpaceVB;
    VertexArray m_ScreenSpaceVA;

    ShaderVertex m_PostProcessVertexShader;
    ShaderFragment m_PostProcessFragmentShader;

    ShaderProgram m_PostProcessShaderProgram;

    VertexBuffer m_NormalizedCubeVB;
    VertexArray m_NormalizedCubeVA;


    ShaderProgram m_SkyBoxShaderProgram;


    CubeMap skybox_texture;

    public:
    static constexpr std::string_view NameString{"SkyBox"};
    
    TestSkyBox(GLFWwindow* window)
    : m_window(window),
      m_camera(window),
      
      m_vertex_shader("dependencies/test_Shaders/TestSkyBox/vertexshader.shader"),
      m_fragment_shader("dependencies/test_Shaders/TestSkyBox/fragmentshader.shader"),
    
      m_shader_program(m_vertex_shader, m_fragment_shader),

      m_PostProcessVertexShader("dependencies/test_Shaders/TestSkyBox/PostProcessVertexShader.shader"),
      m_PostProcessFragmentShader("dependencies/test_Shaders/TestSkyBox/PostProcessFragmentShader.shader"),

      m_PostProcessShaderProgram(m_PostProcessVertexShader, m_PostProcessFragmentShader),
      
      m_SkyBoxShaderProgram("dependencies/test_Shaders/TestSkyBox/SkyBoxVS.shader", 
                            "dependencies/test_Shaders/TestSkyBox/SkyBoxFS.shader"),


      Container1("Assets/3D/TestSkyBox/Container1.obj"),
      Container2("Assets/3D/TestSkyBox/Container2.obj"),
      Plane("Assets/3D/TestSkyBox/Plane.obj"),
      Grass("Assets/3D/TestSkyBox/Grass.obj"),
      Sphere("Assets/3D/TestSkyBox/Sphere.obj"),

      skybox_texture("Assets/3D/TestSkyBox/right.jpg",
                     "Assets/3D/TestSkyBox/left.jpg",
                     "Assets/3D/TestSkyBox/top.jpg",
                     "Assets/3D/TestSkyBox/bottom.jpg",
                     "Assets/3D/TestSkyBox/front.jpg",
                     "Assets/3D/TestSkyBox/back.jpg"
                    )

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);

      m_sun.enabled = true;

      // COMMENTS ARE ONLY FOR MY UNDERSTANDING, as i am currently learing this

      //FrameBuffer configuration

      m_PostProcessFrameBuffer.Bind(); // bind the custom framebuffer
      
      m_PostProcessTexture.Bind();
      m_PostProcessTexture.AllocateOnlyStorage(m_window_width, m_window_height); // allocate gpu storage for a texture of size of (m_window_width * m_window_height)
      m_PostProcessTexture.UnBind();
      
      m_PostProcessRenderBuffer.Bind();
      m_PostProcessRenderBuffer.AllocateOnlyStorage(m_window_width, m_window_height, GL_DEPTH24_STENCIL8);
      m_PostProcessRenderBuffer.UnBind();

      // attaching the texture to framebuffer as a color attachment
      VALIDATE_GL_(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_PostProcessTexture.GetId(), 0));

      //attaching the renderbuffer to the framebuffer object as a depth stencil attachment
      VALIDATE_GL_(glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_PostProcessRenderBuffer.GetId()));

      // check if framebuffer is complete:
        if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
          std::cout << "ERROR::FRAMEBUFFER:: FrameBuffer imcomplete, inspect code" << std::endl;
        }

      m_PostProcessFrameBuffer.UnBind(); // unbind the custom framebuffer;

      m_ScreenSpaceVA.bind();

      m_ScreenSpaceVB.bind(GL_ARRAY_BUFFER);
      m_ScreenSpaceVB.set_data(GL_ARRAY_BUFFER, m_NormalizedScreenSpace, GL_STATIC_DRAW);

      m_ScreenSpaceVA.push_arrtib_pointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)*0);
      m_ScreenSpaceVA.push_arrtib_pointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)*2);

      m_ScreenSpaceVA.enable(0);
      m_ScreenSpaceVA.enable(1);

      m_ScreenSpaceVA.Unbind();


      // setup cube

      m_NormalizedCubeVA.bind();
      
      m_NormalizedCubeVB.bind(GL_ARRAY_BUFFER);
      m_NormalizedCubeVB.set_data(GL_ARRAY_BUFFER, m_NormalizedCube, GL_STATIC_DRAW);
      
      m_NormalizedCubeVA.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float)*3, sizeof(float)*0);

      m_NormalizedCubeVA.enable(0);

      m_NormalizedCubeVA.Unbind();


      // // initializing flashlight
      m_flashlight.enabled = true;
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;

      m_shader_program.SetIgnoreNonExistentUniform(true);

      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      //m_camera.SetCursorInvisible(); 
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(0.0f, 3.0f, 5.58f);

      // VALIDATE_GL_(glEnable(GL_BLEND));
      // VALIDATE_GL_(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      VALIDATE_GL_(glDepthFunc(GL_LEQUAL)); // depth func less than or equal, for skybox having depth of 1.0
      VALIDATE_GL_(glEnable(GL_BLEND));
      
    }

    ~TestSkyBox(){
      //VALIDATE_GL_(glDepthFunc(GL_LESS)); // restore default depth function
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      
      
      m_camera.OnOpenGLRender();

      glm::mat4 view = m_camera.GetViewMatrix();
      

      m_shader_program.Bind();

      m_shader_program.SetUniform1i("rendering_light_source", 0);

      m_shader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_shader_program.SetUniformMat4f("view", view);
      m_shader_program.SetUniformMat4f("projection", m_proj);

      //   // setting directional light
      m_shader_program.SetUniform1i("sun.enabled", m_sun.enabled);
        m_shader_program.SetUniformVec3f("sun.direction", glm::vec3(-1.f, 1.f, 3.f));
        m_shader_program.SetUniformVec3f("sun.ambient", glm::vec3(0.1f));
        m_shader_program.SetUniformVec3f("sun.diffuse", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.specular", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.color", glm::vec3(1.f));

      //   // setting point light
        m_shader_program.SetUniform1i("bulb.enabled", 0); // will be disabled for this scene
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

      //   // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;
        m_shader_program.SetUniform1i("flashlight.enabled", m_flashlight.enabled);

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));




      //   // setting camera
      m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
      

      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 1.f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT));

      
      

      // draw 3d scene
      m_shader_program.Bind();
      //alplha discard is enabled

      m_shader_program.SetUniform1i("alpha_discard", static_cast<int>(true));

      
      Plane.Draw(m_shader_program);
      
      Container1.Draw(m_shader_program);
      Container2.Draw(m_shader_program);
      Sphere.Draw(m_shader_program);
      
      Grass.Draw(m_shader_program);



      // drawing the skybox
      m_SkyBoxShaderProgram.Bind();

      m_NormalizedCubeVA.bind();
      skybox_texture.Bind();

      m_SkyBoxShaderProgram.SetUniform1i("skybox", 0);
      m_SkyBoxShaderProgram.SetUniformMat4f("projection", m_proj);
      m_SkyBoxShaderProgram.SetUniformMat4f("view", view);


      //VALIDATE_GL_(glDepthMask(GL_FALSE));
      VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_NormalizedCube.size() / 3));
      //VALIDATE_GL_(glDepthMask(GL_TRUE));

      m_NormalizedCubeVA.Unbind();
      skybox_texture.UnBind();

      m_SkyBoxShaderProgram.UnBind();






    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
      
      // flashlight on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_F, false)){
        m_flashlight.enabled = !m_flashlight.enabled;
      }

      // sun on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_U, false)){
        m_sun.enabled = !m_sun.enabled;
      }

    }

    void OnImGuiRender(){
      ImGui::Text("Press ESC to disable camera and control mouse cursor");
      ImGui::Text("Press F to toggle flashlight on/off");
      // ImGui::Text("Press G to toggle bulb on/off");
      ImGui::Text("Press U to toggle sun on/off");

      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();


      // ImGui::Text("Select a Post Processing mode :");

      // ImGui::Spacing();
      
      // if(ImGui::Button("None / Original")) {
      //   m_PostProcessMode = PostProcessMode::None;
      // }
      // if(ImGui::Button("Negative / Inversion")) {
      //   m_PostProcessMode = PostProcessMode::Inversion;
      // }
      // if(ImGui::Button("Grayscale")) {
      //   m_PostProcessMode = PostProcessMode::Grayscale;
      // }
      // if(ImGui::Button("Kernel")) {
      //   m_PostProcessMode = PostProcessMode::Kernel;
      // }
      // if(ImGui::Button("Blur")) {
      //   m_PostProcessMode = PostProcessMode::Blur;
      // }
      // if(ImGui::Button("Edge Detection")) {
      //   m_PostProcessMode = PostProcessMode::EdgeDetection;
      // }



    }

    
  };


  class TestSkyBox_Reflection {
    int m_window_width{};
    int m_window_height{};
    GLFWwindow* m_window;
    Camera m_camera;
       
    std::array<float, 4*6> m_NormalizedScreenSpace {
      // screen x,y  |  tex x,y 
      -1.0f,  1.0f,    0.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f,  1.0f,    1.0f, 1.0f,

       1.0f,  1.0f,    1.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f, -1.0f,    1.0f, 0.0f,
    };

    std::array<float, 3*6*6> m_NormalizedCube {
       
        // front
      -0.5f,  0.5f, 0.5f,
      -0.5f, -0.5f, 0.5f,
       0.5f,  0.5f, 0.5f,
          
       0.5f,  0.5f, 0.5f,
      -0.5f, -0.5f, 0.5f,
       0.5f, -0.5f, 0.5f,
          
      // back
          
      -0.5f,  0.5f, -0.5f,
       0.5f,  0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
          
       0.5f,  0.5f, -0.5f,
       0.5f, -0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
      // left
          
      -0.5f,  0.5f,  0.5f,
      -0.5f,  0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
      -0.5f,  0.5f,  0.5f,
      -0.5f, -0.5f, -0.5f,
      -0.5f, -0.5f,  0.5f,
          
          
      //right
          
       0.5f,  0.5f,  0.5f,
       0.5f, -0.5f, -0.5f,
       0.5f,  0.5f, -0.5f,
          
          
       0.5f,  0.5f,  0.5f,
       0.5f, -0.5f,  0.5f,
       0.5f, -0.5f, -0.5f,
          
          
      //up
          
       -0.5f, 0.5f,  0.5f,
        0.5f, 0.5f, -0.5f,
       -0.5f, 0.5f, -0.5f,
          
       -0.5f, 0.5f,  0.5f,
        0.5f, 0.5f,  0.5f,
        0.5f, 0.5f, -0.5f,
          
          
      //down
          
          
       -0.5f, -0.5f,  0.5f,
       -0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
          
          
       -0.5f, -0.5f,  0.5f,
        0.5f, -0.5f,  0.5f,
        0.5f, -0.5f, -0.5f,

    };

    
    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
      bool enabled;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
      bool enabled;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
      bool enabled;
    };

    enum class PostProcessMode{
      None = 0, 
      Inversion = 1, 
      Grayscale = 2, 
      Kernel = 3, 
      Blur = 4, 
      EdgeDetection = 5
    };

    PostProcessMode m_PostProcessMode = PostProcessMode::None; 

    glm::mat4 m_proj;


    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
        
    ShaderProgram m_shader_program;
    
    Model Container1;
    Model Container2;
    Model Plane;
    Model Grass;
    Model Sphere;

    FrameBuffer m_PostProcessFrameBuffer;
    Texture m_PostProcessTexture;
    RenderBuffer m_PostProcessRenderBuffer; 

    VertexBuffer m_ScreenSpaceVB;
    VertexArray m_ScreenSpaceVA;

    ShaderVertex m_PostProcessVertexShader;
    ShaderFragment m_PostProcessFragmentShader;

    ShaderProgram m_PostProcessShaderProgram;

    VertexBuffer m_NormalizedCubeVB;
    VertexArray m_NormalizedCubeVA;


    ShaderProgram m_SkyBoxShaderProgram;


    CubeMap skybox_texture;

    public:
    static constexpr std::string_view NameString{"SkyBox with Reflection"};
    
    TestSkyBox_Reflection(GLFWwindow* window)
    : m_window(window),
      m_camera(window),
      
      m_vertex_shader("dependencies/test_Shaders/TestSkyBox_Reflection/vertexshader.shader"),
      m_fragment_shader("dependencies/test_Shaders/TestSkyBox_Reflection/fragmentshader.shader"),
    
      m_shader_program(m_vertex_shader, m_fragment_shader),

      m_PostProcessVertexShader("dependencies/test_Shaders/TestSkyBox_Reflection/PostProcessVertexShader.shader"),
      m_PostProcessFragmentShader("dependencies/test_Shaders/TestSkyBox_Reflection/PostProcessFragmentShader.shader"),

      m_PostProcessShaderProgram(m_PostProcessVertexShader, m_PostProcessFragmentShader),
      
      m_SkyBoxShaderProgram("dependencies/test_Shaders/TestSkyBox_Reflection/SkyBoxVS.shader", 
                            "dependencies/test_Shaders/TestSkyBox_Reflection/SkyBoxFS.shader"),


      Container1("Assets/3D/TestSkyBox_Reflection/Container1.obj"),
      Container2("Assets/3D/TestSkyBox_Reflection/Container2.obj"),
      Plane("Assets/3D/TestSkyBox_Reflection/Plane.obj"),
      Grass("Assets/3D/TestSkyBox_Reflection/Grass.obj"),
      Sphere("Assets/3D/TestSkyBox_Reflection/Sphere.obj"),

      skybox_texture("Assets/3D/TestSkyBox_Reflection/right.jpg",
                     "Assets/3D/TestSkyBox_Reflection/left.jpg",
                     "Assets/3D/TestSkyBox_Reflection/top.jpg",
                     "Assets/3D/TestSkyBox_Reflection/bottom.jpg",
                     "Assets/3D/TestSkyBox_Reflection/front.jpg",
                     "Assets/3D/TestSkyBox_Reflection/back.jpg"
                    )

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);

      m_sun.enabled = true;

      // COMMENTS ARE ONLY FOR MY UNDERSTANDING, as i am currently learing this

      //FrameBuffer configuration

      m_PostProcessFrameBuffer.Bind(); // bind the custom framebuffer
      
      m_PostProcessTexture.Bind();
      m_PostProcessTexture.AllocateOnlyStorage(m_window_width, m_window_height); // allocate gpu storage for a texture of size of (m_window_width * m_window_height)
      m_PostProcessTexture.UnBind();
      
      m_PostProcessRenderBuffer.Bind();
      m_PostProcessRenderBuffer.AllocateOnlyStorage(m_window_width, m_window_height, GL_DEPTH24_STENCIL8);
      m_PostProcessRenderBuffer.UnBind();

      // attaching the texture to framebuffer as a color attachment
      VALIDATE_GL_(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_PostProcessTexture.GetId(), 0));

      //attaching the renderbuffer to the framebuffer object as a depth stencil attachment
      VALIDATE_GL_(glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_PostProcessRenderBuffer.GetId()));

      // check if framebuffer is complete:
        if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
          std::cout << "ERROR::FRAMEBUFFER:: FrameBuffer imcomplete, inspect code" << std::endl;
        }

      m_PostProcessFrameBuffer.UnBind(); // unbind the custom framebuffer;

      m_ScreenSpaceVA.bind();

      m_ScreenSpaceVB.bind(GL_ARRAY_BUFFER);
      m_ScreenSpaceVB.set_data(GL_ARRAY_BUFFER, m_NormalizedScreenSpace, GL_STATIC_DRAW);

      m_ScreenSpaceVA.push_arrtib_pointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)*0);
      m_ScreenSpaceVA.push_arrtib_pointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)*2);

      m_ScreenSpaceVA.enable(0);
      m_ScreenSpaceVA.enable(1);

      m_ScreenSpaceVA.Unbind();


      // setup cube

      m_NormalizedCubeVA.bind();
      
      m_NormalizedCubeVB.bind(GL_ARRAY_BUFFER);
      m_NormalizedCubeVB.set_data(GL_ARRAY_BUFFER, m_NormalizedCube, GL_STATIC_DRAW);
      
      m_NormalizedCubeVA.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float)*3, sizeof(float)*0);

      m_NormalizedCubeVA.enable(0);

      m_NormalizedCubeVA.Unbind();


      // // initializing flashlight
      m_flashlight.enabled = false; // false for this test
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;

      m_shader_program.SetIgnoreNonExistentUniform(true);

      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      //m_camera.SetCursorInvisible(); 
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(0.0f, 3.0f, 5.58f);

      // VALIDATE_GL_(glEnable(GL_BLEND));
      // VALIDATE_GL_(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      VALIDATE_GL_(glDepthFunc(GL_LEQUAL)); // depth func less than or equal, for skybox having depth of 1.0
      VALIDATE_GL_(glEnable(GL_BLEND));
      
    }

    ~TestSkyBox_Reflection(){
      //VALIDATE_GL_(glDepthFunc(GL_LESS)); // restore default depth function
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      
      
      m_camera.OnOpenGLRender();

      glm::mat4 view = m_camera.GetViewMatrix();
      

      m_shader_program.Bind();

      m_shader_program.SetUniform1i("rendering_light_source", 0);

      m_shader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_shader_program.SetUniformMat4f("view", view);
      m_shader_program.SetUniformMat4f("projection", m_proj);

      //   // setting directional light
      m_shader_program.SetUniform1i("sun.enabled", m_sun.enabled);
        m_shader_program.SetUniformVec3f("sun.direction", glm::vec3(-1.f, 1.f, 3.f));
        m_shader_program.SetUniformVec3f("sun.ambient", glm::vec3(0.1f));
        m_shader_program.SetUniformVec3f("sun.diffuse", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.specular", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.color", glm::vec3(1.f));

      //   // setting point light
        m_shader_program.SetUniform1i("bulb.enabled", 0); // will be disabled for this scene
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

      //   // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;
        m_shader_program.SetUniform1i("flashlight.enabled", m_flashlight.enabled);

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));

        skybox_texture.Bind(2); // slot 2 because the model shaders might have tetxure diffuse and specular as 0 and 1;
        m_shader_program.SetUniform1i("skybox", 2); 



      //   // setting camera
      m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
      

      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 1.f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT));

      
      

      // draw 3d scene
      m_shader_program.Bind();
      //alplha discard is enabled

      m_shader_program.SetUniform1i("alpha_discard", static_cast<int>(true));

      
      Plane.Draw(m_shader_program);
      
      Container1.Draw(m_shader_program);
      Container2.Draw(m_shader_program);
      Sphere.Draw(m_shader_program);
      
      Grass.Draw(m_shader_program);



      // drawing the skybox
      m_SkyBoxShaderProgram.Bind();

      m_NormalizedCubeVA.bind();
      skybox_texture.Bind();

      m_SkyBoxShaderProgram.SetUniform1i("skybox", 0);
      m_SkyBoxShaderProgram.SetUniformMat4f("projection", m_proj);
      m_SkyBoxShaderProgram.SetUniformMat4f("view", view);


      //VALIDATE_GL_(glDepthMask(GL_FALSE));
      VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_NormalizedCube.size() / 3));
      //VALIDATE_GL_(glDepthMask(GL_TRUE));

      m_NormalizedCubeVA.Unbind();
      skybox_texture.UnBind();

      m_SkyBoxShaderProgram.UnBind();






    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
      
      // flashlight on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_F, false)){
        m_flashlight.enabled = !m_flashlight.enabled;
      }

      // sun on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_U, false)){
        m_sun.enabled = !m_sun.enabled;
      }

    }

    void OnImGuiRender(){
      ImGui::Text("Press ESC to disable camera and control mouse cursor");
      ImGui::Text("Press F to toggle flashlight on/off");
      // ImGui::Text("Press G to toggle bulb on/off");
      ImGui::Text("Press U to toggle sun on/off");

      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();


      // ImGui::Text("Select a Post Processing mode :");

      // ImGui::Spacing();
      
      // if(ImGui::Button("None / Original")) {
      //   m_PostProcessMode = PostProcessMode::None;
      // }
      // if(ImGui::Button("Negative / Inversion")) {
      //   m_PostProcessMode = PostProcessMode::Inversion;
      // }
      // if(ImGui::Button("Grayscale")) {
      //   m_PostProcessMode = PostProcessMode::Grayscale;
      // }
      // if(ImGui::Button("Kernel")) {
      //   m_PostProcessMode = PostProcessMode::Kernel;
      // }
      // if(ImGui::Button("Blur")) {
      //   m_PostProcessMode = PostProcessMode::Blur;
      // }
      // if(ImGui::Button("Edge Detection")) {
      //   m_PostProcessMode = PostProcessMode::EdgeDetection;
      // }



    }

    
  };

  class TestSkyBox_Refraction {
    int m_window_width{};
    int m_window_height{};
    GLFWwindow* m_window;
    Camera m_camera;
       
    std::array<float, 4*6> m_NormalizedScreenSpace {
      // screen x,y  |  tex x,y 
      -1.0f,  1.0f,    0.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f,  1.0f,    1.0f, 1.0f,

       1.0f,  1.0f,    1.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f, -1.0f,    1.0f, 0.0f,
    };

    std::array<float, 3*6*6> m_NormalizedCube {
       
        // front
      -0.5f,  0.5f, 0.5f,
      -0.5f, -0.5f, 0.5f,
       0.5f,  0.5f, 0.5f,
          
       0.5f,  0.5f, 0.5f,
      -0.5f, -0.5f, 0.5f,
       0.5f, -0.5f, 0.5f,
          
      // back
          
      -0.5f,  0.5f, -0.5f,
       0.5f,  0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
          
       0.5f,  0.5f, -0.5f,
       0.5f, -0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
      // left
          
      -0.5f,  0.5f,  0.5f,
      -0.5f,  0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
      -0.5f,  0.5f,  0.5f,
      -0.5f, -0.5f, -0.5f,
      -0.5f, -0.5f,  0.5f,
          
          
      //right
          
       0.5f,  0.5f,  0.5f,
       0.5f, -0.5f, -0.5f,
       0.5f,  0.5f, -0.5f,
          
          
       0.5f,  0.5f,  0.5f,
       0.5f, -0.5f,  0.5f,
       0.5f, -0.5f, -0.5f,
          
          
      //up
          
       -0.5f, 0.5f,  0.5f,
        0.5f, 0.5f, -0.5f,
       -0.5f, 0.5f, -0.5f,
          
       -0.5f, 0.5f,  0.5f,
        0.5f, 0.5f,  0.5f,
        0.5f, 0.5f, -0.5f,
          
          
      //down
          
          
       -0.5f, -0.5f,  0.5f,
       -0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
          
          
       -0.5f, -0.5f,  0.5f,
        0.5f, -0.5f,  0.5f,
        0.5f, -0.5f, -0.5f,

    };

    
    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
      bool enabled;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
      bool enabled;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
      bool enabled;
    };

    enum class PostProcessMode{
      None = 0, 
      Inversion = 1, 
      Grayscale = 2, 
      Kernel = 3, 
      Blur = 4, 
      EdgeDetection = 5
    };

    PostProcessMode m_PostProcessMode = PostProcessMode::None; 

    glm::mat4 m_proj;


    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
        
    ShaderProgram m_shader_program;
    
    Model Container1;
    Model Container2;
    Model Plane;
    Model Grass;
    Model Sphere;

    FrameBuffer m_PostProcessFrameBuffer;
    Texture m_PostProcessTexture;
    RenderBuffer m_PostProcessRenderBuffer; 

    VertexBuffer m_ScreenSpaceVB;
    VertexArray m_ScreenSpaceVA;

    ShaderVertex m_PostProcessVertexShader;
    ShaderFragment m_PostProcessFragmentShader;

    ShaderProgram m_PostProcessShaderProgram;

    VertexBuffer m_NormalizedCubeVB;
    VertexArray m_NormalizedCubeVA;


    ShaderProgram m_SkyBoxShaderProgram;


    CubeMap skybox_texture;

    public:
    static constexpr std::string_view NameString{"SkyBox with Refraction"};
    
    TestSkyBox_Refraction(GLFWwindow* window)
    : m_window(window),
      m_camera(window),
      
      m_vertex_shader("dependencies/test_Shaders/TestSkyBox_Refraction/vertexshader.shader"),
      m_fragment_shader("dependencies/test_Shaders/TestSkyBox_Refraction/fragmentshader.shader"),
    
      m_shader_program(m_vertex_shader, m_fragment_shader),

      m_PostProcessVertexShader("dependencies/test_Shaders/TestSkyBox_Refraction/PostProcessVertexShader.shader"),
      m_PostProcessFragmentShader("dependencies/test_Shaders/TestSkyBox_Refraction/PostProcessFragmentShader.shader"),

      m_PostProcessShaderProgram(m_PostProcessVertexShader, m_PostProcessFragmentShader),
      
      m_SkyBoxShaderProgram("dependencies/test_Shaders/TestSkyBox_Refraction/SkyBoxVS.shader", 
                            "dependencies/test_Shaders/TestSkyBox_Refraction/SkyBoxFS.shader"),


      Container1("Assets/3D/TestSkyBox_Refraction/Container1.obj"),
      Container2("Assets/3D/TestSkyBox_Refraction/Container2.obj"),
      Plane("Assets/3D/TestSkyBox_Refraction/Plane.obj"),
      Grass("Assets/3D/TestSkyBox_Refraction/Grass.obj"),
      Sphere("Assets/3D/TestSkyBox_Refraction/Sphere.obj"),

      skybox_texture("Assets/3D/TestSkyBox_Refraction/right.jpg",
                     "Assets/3D/TestSkyBox_Refraction/left.jpg",
                     "Assets/3D/TestSkyBox_Refraction/top.jpg",
                     "Assets/3D/TestSkyBox_Refraction/bottom.jpg",
                     "Assets/3D/TestSkyBox_Refraction/front.jpg",
                     "Assets/3D/TestSkyBox_Refraction/back.jpg"
                    )

    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);

      m_sun.enabled = true;

      // COMMENTS ARE ONLY FOR MY UNDERSTANDING, as i am currently learing this

      //FrameBuffer configuration

      m_PostProcessFrameBuffer.Bind(); // bind the custom framebuffer
      
      m_PostProcessTexture.Bind();
      m_PostProcessTexture.AllocateOnlyStorage(m_window_width, m_window_height); // allocate gpu storage for a texture of size of (m_window_width * m_window_height)
      m_PostProcessTexture.UnBind();
      
      m_PostProcessRenderBuffer.Bind();
      m_PostProcessRenderBuffer.AllocateOnlyStorage(m_window_width, m_window_height, GL_DEPTH24_STENCIL8);
      m_PostProcessRenderBuffer.UnBind();

      // attaching the texture to framebuffer as a color attachment
      VALIDATE_GL_(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_PostProcessTexture.GetId(), 0));

      //attaching the renderbuffer to the framebuffer object as a depth stencil attachment
      VALIDATE_GL_(glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_PostProcessRenderBuffer.GetId()));

      // check if framebuffer is complete:
        if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
          std::cout << "ERROR::FRAMEBUFFER:: FrameBuffer imcomplete, inspect code" << std::endl;
        }

      m_PostProcessFrameBuffer.UnBind(); // unbind the custom framebuffer;

      m_ScreenSpaceVA.bind();

      m_ScreenSpaceVB.bind(GL_ARRAY_BUFFER);
      m_ScreenSpaceVB.set_data(GL_ARRAY_BUFFER, m_NormalizedScreenSpace, GL_STATIC_DRAW);

      m_ScreenSpaceVA.push_arrtib_pointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)*0);
      m_ScreenSpaceVA.push_arrtib_pointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)*2);

      m_ScreenSpaceVA.enable(0);
      m_ScreenSpaceVA.enable(1);

      m_ScreenSpaceVA.Unbind();


      // setup cube

      m_NormalizedCubeVA.bind();
      
      m_NormalizedCubeVB.bind(GL_ARRAY_BUFFER);
      m_NormalizedCubeVB.set_data(GL_ARRAY_BUFFER, m_NormalizedCube, GL_STATIC_DRAW);
      
      m_NormalizedCubeVA.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float)*3, sizeof(float)*0);

      m_NormalizedCubeVA.enable(0);

      m_NormalizedCubeVA.Unbind();


      // // initializing flashlight
      m_flashlight.enabled = false; // false for this test
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;

      m_shader_program.SetIgnoreNonExistentUniform(true);

      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      //m_camera.SetCursorInvisible(); 
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(0.0f, 3.0f, 5.58f);

      // VALIDATE_GL_(glEnable(GL_BLEND));
      // VALIDATE_GL_(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      VALIDATE_GL_(glDepthFunc(GL_LEQUAL)); // depth func less than or equal, for skybox having depth of 1.0
      VALIDATE_GL_(glEnable(GL_BLEND));
      
    }

    ~TestSkyBox_Refraction(){
      //VALIDATE_GL_(glDepthFunc(GL_LESS)); // restore default depth function
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      
      
      m_camera.OnOpenGLRender();

      glm::mat4 view = m_camera.GetViewMatrix();
      

      m_shader_program.Bind();

      m_shader_program.SetUniform1i("rendering_light_source", 0);

      m_shader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_shader_program.SetUniformMat4f("view", view);
      m_shader_program.SetUniformMat4f("projection", m_proj);

      //   // setting directional light
      m_shader_program.SetUniform1i("sun.enabled", m_sun.enabled);
        m_shader_program.SetUniformVec3f("sun.direction", glm::vec3(-1.f, 1.f, 3.f));
        m_shader_program.SetUniformVec3f("sun.ambient", glm::vec3(0.1f));
        m_shader_program.SetUniformVec3f("sun.diffuse", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.specular", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.color", glm::vec3(1.f));

      //   // setting point light
        m_shader_program.SetUniform1i("bulb.enabled", 0); // will be disabled for this scene
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

      //   // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;
        m_shader_program.SetUniform1i("flashlight.enabled", m_flashlight.enabled);

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));

        skybox_texture.Bind(2); // slot 2 because the model shaders might have tetxure diffuse and specular as 0 and 1;
        m_shader_program.SetUniform1i("skybox", 2); 



      //   // setting camera
      m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());
      

      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 1.f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT));

      
      

      // draw 3d scene
      m_shader_program.Bind();
      //alplha discard is enabled

      m_shader_program.SetUniform1i("alpha_discard", static_cast<int>(true));

      
      Plane.Draw(m_shader_program);
      
      Container1.Draw(m_shader_program);
      Container2.Draw(m_shader_program);
      Sphere.Draw(m_shader_program);
      
      Grass.Draw(m_shader_program);



      // drawing the skybox
      m_SkyBoxShaderProgram.Bind();

      m_NormalizedCubeVA.bind();
      skybox_texture.Bind();

      m_SkyBoxShaderProgram.SetUniform1i("skybox", 0);
      m_SkyBoxShaderProgram.SetUniformMat4f("projection", m_proj);
      m_SkyBoxShaderProgram.SetUniformMat4f("view", view);


      //VALIDATE_GL_(glDepthMask(GL_FALSE));
      VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_NormalizedCube.size() / 3));
      //VALIDATE_GL_(glDepthMask(GL_TRUE));

      m_NormalizedCubeVA.Unbind();
      skybox_texture.UnBind();

      m_SkyBoxShaderProgram.UnBind();






    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
      
      // flashlight on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_F, false)){
        m_flashlight.enabled = !m_flashlight.enabled;
      }

      // sun on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_U, false)){
        m_sun.enabled = !m_sun.enabled;
      }

    }

    void OnImGuiRender(){
      ImGui::Text("Press ESC to disable camera and control mouse cursor");
      ImGui::Text("Press F to toggle flashlight on/off");
      // ImGui::Text("Press G to toggle bulb on/off");
      ImGui::Text("Press U to toggle sun on/off");

      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();


      // ImGui::Text("Select a Post Processing mode :");

      // ImGui::Spacing();
      
      // if(ImGui::Button("None / Original")) {
      //   m_PostProcessMode = PostProcessMode::None;
      // }
      // if(ImGui::Button("Negative / Inversion")) {
      //   m_PostProcessMode = PostProcessMode::Inversion;
      // }
      // if(ImGui::Button("Grayscale")) {
      //   m_PostProcessMode = PostProcessMode::Grayscale;
      // }
      // if(ImGui::Button("Kernel")) {
      //   m_PostProcessMode = PostProcessMode::Kernel;
      // }
      // if(ImGui::Button("Blur")) {
      //   m_PostProcessMode = PostProcessMode::Blur;
      // }
      // if(ImGui::Button("Edge Detection")) {
      //   m_PostProcessMode = PostProcessMode::EdgeDetection;
      // }



    }

    
  };


  class TestPolygonSlicing {
    int m_window_width{};
    int m_window_height{};
    GLFWwindow* m_window;
    Camera m_camera;
       
    std::array<float, 4*6> m_NormalizedScreenSpace {
      // screen x,y  |  tex x,y 
      -1.0f,  1.0f,    0.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f,  1.0f,    1.0f, 1.0f,

       1.0f,  1.0f,    1.0f, 1.0f,
      -1.0f, -1.0f,    0.0f, 0.0f,
       1.0f, -1.0f,    1.0f, 0.0f,
    };

    std::array<float, 3*6*6> m_NormalizedCube {
       
        // front
      -0.5f,  0.5f, 0.5f,
      -0.5f, -0.5f, 0.5f,
       0.5f,  0.5f, 0.5f,
          
       0.5f,  0.5f, 0.5f,
      -0.5f, -0.5f, 0.5f,
       0.5f, -0.5f, 0.5f,
          
      // back
          
      -0.5f,  0.5f, -0.5f,
       0.5f,  0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
          
       0.5f,  0.5f, -0.5f,
       0.5f, -0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
      // left
          
      -0.5f,  0.5f,  0.5f,
      -0.5f,  0.5f, -0.5f,
      -0.5f, -0.5f, -0.5f,
          
      -0.5f,  0.5f,  0.5f,
      -0.5f, -0.5f, -0.5f,
      -0.5f, -0.5f,  0.5f,
          
          
      //right
          
       0.5f,  0.5f,  0.5f,
       0.5f, -0.5f, -0.5f,
       0.5f,  0.5f, -0.5f,
          
          
       0.5f,  0.5f,  0.5f,
       0.5f, -0.5f,  0.5f,
       0.5f, -0.5f, -0.5f,
          
          
      //up
          
       -0.5f, 0.5f,  0.5f,
        0.5f, 0.5f, -0.5f,
       -0.5f, 0.5f, -0.5f,
          
       -0.5f, 0.5f,  0.5f,
        0.5f, 0.5f,  0.5f,
        0.5f, 0.5f, -0.5f,
          
          
      //down
          
          
       -0.5f, -0.5f,  0.5f,
       -0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
          
          
       -0.5f, -0.5f,  0.5f,
        0.5f, -0.5f,  0.5f,
        0.5f, -0.5f, -0.5f,

    };

    
    struct DirectionalLight{
    	glm::vec3 direction;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
      glm::vec3 color;
      bool enabled;
    };

    struct PointLight {
    	glm::vec3 scale;
      glm::mat4 mat_model;
      
      glm::vec3 pos;

    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;

    	glm::vec3 color;

    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
      bool enabled;
    };

    struct Spotlight {
    	glm::vec3 pos;
    	glm::vec3 color;
    	glm::vec3 direction;
    	glm::vec3 ambient;
    	glm::vec3 diffuse;
    	glm::vec3 specular;
    	float atten_constant;
    	float atten_linear;
    	float atten_quadratic;
    	float cutOff;
    	float outerCutOff;
      bool enabled;
    };

    enum class PostProcessMode{
      None = 0, 
      Inversion = 1, 
      Grayscale = 2, 
      Kernel = 3, 
      Blur = 4, 
      EdgeDetection = 5
    };

    PostProcessMode m_PostProcessMode = PostProcessMode::None; 

    glm::mat4 m_proj;


    DirectionalLight m_sun;
    PointLight m_bulb;
    Spotlight m_flashlight;

    ShaderVertex m_vertex_shader;
    ShaderFragment m_fragment_shader;
        
    ShaderProgram m_shader_program;
    
    Model Container1;
    Model Container2;
    Model Plane;
    Model Grass;
    Model Sphere;

    FrameBuffer m_PostProcessFrameBuffer;
    Texture m_PostProcessTexture;
    RenderBuffer m_PostProcessRenderBuffer; 

    VertexBuffer m_ScreenSpaceVB;
    VertexArray m_ScreenSpaceVA;

    ShaderVertex m_PostProcessVertexShader;
    ShaderFragment m_PostProcessFragmentShader;

    ShaderProgram m_PostProcessShaderProgram;

    VertexBuffer m_NormalizedCubeVB;
    VertexArray m_NormalizedCubeVA;


    ShaderProgram m_SkyBoxShaderProgram;


    CubeMap skybox_texture;

    ShaderProgram m_SlicingBoxShaderProgram;

    glm::vec3 slicing_box_min_NoTransform;
    glm::vec3 slicing_box_max_NoTransform;
    glm::mat4 slicing_box_inverse_model;


    bool slicing_box_preview{true};
    public:
    static constexpr std::string_view NameString{"Polygon Slicing (out of defined-bounds fragment discard)"};
    
    TestPolygonSlicing(GLFWwindow* window)
    : m_window(window),
      m_camera(window),
      
      m_vertex_shader("dependencies/test_Shaders/TestPolygonSlicing/vertexshader.shader"),
      m_fragment_shader("dependencies/test_Shaders/TestPolygonSlicing/fragmentshader.shader"),
    
      m_shader_program(m_vertex_shader, m_fragment_shader),

      m_PostProcessVertexShader("dependencies/test_Shaders/TestPolygonSlicing/PostProcessVertexShader.shader"),
      m_PostProcessFragmentShader("dependencies/test_Shaders/TestPolygonSlicing/PostProcessFragmentShader.shader"),

      m_PostProcessShaderProgram(m_PostProcessVertexShader, m_PostProcessFragmentShader),
      
      m_SkyBoxShaderProgram("dependencies/test_Shaders/TestPolygonSlicing/SkyBoxVS.shader", 
                            "dependencies/test_Shaders/TestPolygonSlicing/SkyBoxFS.shader"),


      Container1("Assets/3D/TestPolygonSlicing/Container1.obj"),
      Container2("Assets/3D/TestPolygonSlicing/Container2.obj"),
      Plane("Assets/3D/TestPolygonSlicing/Plane.obj"),
      Grass("Assets/3D/TestPolygonSlicing/Grass.obj"),
      Sphere("Assets/3D/TestPolygonSlicing/Sphere.obj"),

      skybox_texture("Assets/3D/TestPolygonSlicing/right.jpg",
                     "Assets/3D/TestPolygonSlicing/left.jpg",
                     "Assets/3D/TestPolygonSlicing/top.jpg",
                     "Assets/3D/TestPolygonSlicing/bottom.jpg",
                     "Assets/3D/TestPolygonSlicing/front.jpg",
                     "Assets/3D/TestPolygonSlicing/back.jpg"
                    ),
      m_SlicingBoxShaderProgram("dependencies/test_Shaders/TestPolygonSlicing/slicingboxVS.shader", 
                            "dependencies/test_Shaders/TestPolygonSlicing/slicingboxFS.shader"),
      slicing_box_min_NoTransform(-0.5f),
      slicing_box_max_NoTransform(0.5f)


    {
      std::cout << NameString << " Constructed\n";

      glfwGetWindowSize(window, &m_window_width, &m_window_height);
      m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(m_window_width) / static_cast<float>(m_window_height), 0.1f, 100.0f);

      m_sun.enabled = true;

      // COMMENTS ARE ONLY FOR MY UNDERSTANDING, as i am currently learing this

      //FrameBuffer configuration

      m_PostProcessFrameBuffer.Bind(); // bind the custom framebuffer
      
      m_PostProcessTexture.Bind();
      m_PostProcessTexture.AllocateOnlyStorage(m_window_width, m_window_height); // allocate gpu storage for a texture of size of (m_window_width * m_window_height)
      m_PostProcessTexture.UnBind();
      
      m_PostProcessRenderBuffer.Bind();
      m_PostProcessRenderBuffer.AllocateOnlyStorage(m_window_width, m_window_height, GL_DEPTH24_STENCIL8);
      m_PostProcessRenderBuffer.UnBind();

      // attaching the texture to framebuffer as a color attachment
      VALIDATE_GL_(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_PostProcessTexture.GetId(), 0));

      //attaching the renderbuffer to the framebuffer object as a depth stencil attachment
      VALIDATE_GL_(glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_PostProcessRenderBuffer.GetId()));

      // check if framebuffer is complete:
        if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
          std::cout << "ERROR::FRAMEBUFFER:: FrameBuffer imcomplete, inspect code" << std::endl;
        }

      m_PostProcessFrameBuffer.UnBind(); // unbind the custom framebuffer;

      m_ScreenSpaceVA.bind();

      m_ScreenSpaceVB.bind(GL_ARRAY_BUFFER);
      m_ScreenSpaceVB.set_data(GL_ARRAY_BUFFER, m_NormalizedScreenSpace, GL_STATIC_DRAW);

      m_ScreenSpaceVA.push_arrtib_pointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)*0);
      m_ScreenSpaceVA.push_arrtib_pointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, sizeof(float)*2);

      m_ScreenSpaceVA.enable(0);
      m_ScreenSpaceVA.enable(1);

      m_ScreenSpaceVA.Unbind();


      // setup cube

      m_NormalizedCubeVA.bind();
      
      m_NormalizedCubeVB.bind(GL_ARRAY_BUFFER);
      m_NormalizedCubeVB.set_data(GL_ARRAY_BUFFER, m_NormalizedCube, GL_STATIC_DRAW);
      
      m_NormalizedCubeVA.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float)*3, sizeof(float)*0);

      m_NormalizedCubeVA.enable(0);

      m_NormalizedCubeVA.Unbind();


      // // initializing flashlight
      m_flashlight.enabled = false; // false for this test
      m_flashlight.pos = m_camera.GetPosition(); // !!!! TO BE DONE EVERY FRAME
      m_flashlight.color = glm::vec3(1.0f);
      m_flashlight.direction = m_camera.cameraFront; // !!!! TO BE DONE EVERY FRAME
      m_flashlight.ambient = m_flashlight.color - glm::vec3(0.95f);
      m_flashlight.diffuse = m_flashlight.color;
      m_flashlight.specular = m_flashlight.color;
      m_flashlight.atten_constant = 1.0f;
      m_flashlight.atten_linear = 0.022f;
      m_flashlight.atten_quadratic = 0.0019f;

      m_shader_program.SetIgnoreNonExistentUniform(true);

      m_camera.SetCameraEnabled();
      m_camera.SetDragStyleCamera();
      m_camera.SetCursorVisible(); // we want the cursor to be visible for a drag style camera
      //m_camera.SetCursorInvisible(); 
      // allow proper keyboard and mouse sharing with imgui
      m_camera.SetMouseSharedWithImGui();
      m_camera.SetKeyboardSharedWithImGui();

      m_camera.cameraPos = glm::vec3(0.0f, 3.0f, 5.58f);

      // VALIDATE_GL_(glEnable(GL_BLEND));
      // VALIDATE_GL_(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

      VALIDATE_GL_(glEnable(GL_DEPTH_TEST));
      VALIDATE_GL_(glDepthFunc(GL_LEQUAL)); // depth func less than or equal, for skybox having depth of 1.0
      VALIDATE_GL_(glEnable(GL_BLEND));
      DEFAULT_GL_BLENDING_;
      
    }

    ~TestPolygonSlicing(){
      //VALIDATE_GL_(glDepthFunc(GL_LESS)); // restore default depth function
      std::cout << NameString << " Deconstructed\n";
    }

    void OnOpenGLRender(){
      
      
      m_camera.OnOpenGLRender();

      glm::mat4 view = m_camera.GetViewMatrix();
      

      m_shader_program.Bind();

      m_shader_program.SetUniform1i("rendering_light_source", 0);

      m_shader_program.SetUniformMat4f("model", glm::translate(glm::mat4(1.f), glm::vec3(0.0f)));
      m_shader_program.SetUniformMat4f("view", view);
      m_shader_program.SetUniformMat4f("projection", m_proj);

      //   // setting directional light
      m_shader_program.SetUniform1i("sun.enabled", m_sun.enabled);
        m_shader_program.SetUniformVec3f("sun.direction", glm::vec3(-1.f, 1.f, 3.f));
        m_shader_program.SetUniformVec3f("sun.ambient", glm::vec3(0.1f));
        m_shader_program.SetUniformVec3f("sun.diffuse", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.specular", glm::vec3(1.f));
        m_shader_program.SetUniformVec3f("sun.color", glm::vec3(1.f));

      //   // setting point light
        m_shader_program.SetUniform1i("bulb.enabled", 0); // will be disabled for this scene
        m_shader_program.SetUniformVec3f("bulb.pos", m_bulb.pos);
        m_shader_program.SetUniformVec3f("bulb.ambient", m_bulb.ambient);
        m_shader_program.SetUniformVec3f("bulb.diffuse", m_bulb.diffuse);
        m_shader_program.SetUniformVec3f("bulb.specular", m_bulb.specular);
        m_shader_program.SetUniformVec3f("bulb.color", m_bulb.color);
        m_shader_program.SetUniform1f("bulb.atten_constant", m_bulb.atten_constant);
        m_shader_program.SetUniform1f("bulb.atten_linear", m_bulb.atten_linear);
        m_shader_program.SetUniform1f("bulb.atten_quadratic", m_bulb.atten_quadratic);

      //   // setting spotlight
        m_flashlight.pos = m_camera.GetPosition();
        m_flashlight.direction = m_camera.cameraFront;
        m_shader_program.SetUniform1i("flashlight.enabled", m_flashlight.enabled);

        m_shader_program.SetUniformVec3f("flashlight.pos", m_flashlight.pos);
        m_shader_program.SetUniformVec3f("flashlight.direction", m_flashlight.direction);
        m_shader_program.SetUniformVec3f("flashlight.ambient", m_flashlight.ambient);
        m_shader_program.SetUniformVec3f("flashlight.diffuse", m_flashlight.diffuse);
        m_shader_program.SetUniformVec3f("flashlight.specular", m_flashlight.specular);
        m_shader_program.SetUniformVec3f("flashlight.color", m_flashlight.color);
        m_shader_program.SetUniform1f("flashlight.atten_constant", m_flashlight.atten_constant);
        m_shader_program.SetUniform1f("flashlight.atten_linear", m_flashlight.atten_linear);
        m_shader_program.SetUniform1f("flashlight.atten_quadratic", m_flashlight.atten_quadratic);
        m_shader_program.SetUniform1f("flashlight.cutOff", glm::cos(glm::radians(12.5f)));
        m_shader_program.SetUniform1f("flashlight.outerCutOff", glm::cos(glm::radians(15.5f)));

        skybox_texture.Bind(2); // slot 2 because the model shaders might have tetxure diffuse and specular as 0 and 1;
        m_shader_program.SetUniform1i("skybox", 2); 



      //   // setting camera
      m_shader_program.SetUniformVec3f("camera.pos", m_camera.GetPosition());

      // setting slicing data
      m_shader_program.SetUniformVec3f("slicing_box_min_NoTransform", slicing_box_min_NoTransform);
      m_shader_program.SetUniformVec3f("slicing_box_max_NoTransform", slicing_box_max_NoTransform);

      //
      glm::mat4 slicing_box_model(1.0f);
      slicing_box_model = glm::translate(slicing_box_model, m_camera.GetPosition() );
      slicing_box_model = glm::translate(slicing_box_model, m_camera.cameraFront * glm::vec3(2));
      
      glm::mat4 rotation(1.0f); 

      glm::vec3 front = glm::normalize(m_camera.cameraFront);
      glm::vec3 right = glm::normalize(glm::cross(m_camera.cameraFront, m_camera.cameraUp));
      glm::vec3 up = glm::normalize(glm::cross(right, front));


      rotation[0] = glm::vec4(right, 0.0f);
      rotation[1] = glm::vec4(up, 0.0f);
      rotation[2] = glm::vec4(-front, 0.0f);



      // slicing_box_model = glm::rotate(slicing_box_model, glm::radians(-m_camera.yaw), glm::vec3(0.0f, 1.0f, 0.0f));
      // slicing_box_model = glm::rotate(slicing_box_model, glm::radians(m_camera.pitch), glm::vec3(1.0f, 0.0f, 0.0f));



      slicing_box_model *= rotation;

      slicing_box_inverse_model = glm::inverse(slicing_box_model);

      m_shader_program.SetUniformMat4f("slicing_box_inverse_model", slicing_box_inverse_model);


      VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 1.f));
      VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT));

      
      

      // // draw 3d scene
      m_shader_program.Bind();
      //alplha discard is enabled
      

      m_shader_program.SetUniform1i("alpha_discard", static_cast<int>(true));
      
      Plane.Draw(m_shader_program);
      
      Container1.Draw(m_shader_program);
      Container2.Draw(m_shader_program);
      Sphere.Draw(m_shader_program);
      
      Grass.Draw(m_shader_program);

      


      // drawing the skybox
      m_SkyBoxShaderProgram.Bind();

      m_NormalizedCubeVA.bind();
      skybox_texture.Bind();

      m_SkyBoxShaderProgram.SetUniform1i("skybox", 0);
      m_SkyBoxShaderProgram.SetUniformMat4f("projection", m_proj);
      m_SkyBoxShaderProgram.SetUniformMat4f("view", view);


      //VALIDATE_GL_(glDepthMask(GL_FALSE));
      VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_NormalizedCube.size() / 3));
      //VALIDATE_GL_(glDepthMask(GL_TRUE));

      m_NormalizedCubeVA.Unbind();
      skybox_texture.UnBind();

      m_SkyBoxShaderProgram.UnBind();




      // drawing the slicing box
      m_SlicingBoxShaderProgram.Bind();

      m_NormalizedCubeVA.bind();

      
      m_SlicingBoxShaderProgram.SetUniformMat4f("model", slicing_box_model);
      m_SlicingBoxShaderProgram.SetUniformMat4f("view", view);
      m_SlicingBoxShaderProgram.SetUniformMat4f("projection", m_proj);
      m_SlicingBoxShaderProgram.SetUniform1i("slicing_box_preview", slicing_box_preview);

      VALIDATE_GL_(glDepthMask(GL_FALSE));
      VALIDATE_GL_(glDrawArrays(GL_TRIANGLES, 0, m_NormalizedCube.size() / 3));
      VALIDATE_GL_(glDepthMask(GL_TRUE));
      m_NormalizedCubeVA.Unbind();

      m_SlicingBoxShaderProgram.UnBind();





    }

    void processInput(){
      m_camera.predefined_generic_WASD_control();
      
      // flashlight on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_F, false)){
        m_flashlight.enabled = !m_flashlight.enabled;
      }

      // sun on/off control
      if (ImGui::IsKeyPressed(ImGuiKey_U, false)){
        m_sun.enabled = !m_sun.enabled;
      }

      // slicing box preview on off
      if (ImGui::IsKeyPressed(ImGuiKey_P, false)){
        slicing_box_preview = !slicing_box_preview;
      }
       
      // set slicing coordinates
      if (ImGui::IsKeyPressed(ImGuiKey_C, false)){
        
      }

    }

    void OnImGuiRender(){
      ImGui::Text("Press ESC to disable camera and control mouse cursor");
      ImGui::Text("Press F to toggle flashlight on/off");
      // ImGui::Text("Press G to toggle bulb on/off");
      ImGui::Text("Press U to toggle sun on/off");
      ImGui::Text("Press P to toggle slicing box preview on/off");


      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();
      ImGui::Spacing();


      // ImGui::Text("Select a Post Processing mode :");

      // ImGui::Spacing();
      
      // if(ImGui::Button("None / Original")) {
      //   m_PostProcessMode = PostProcessMode::None;
      // }
      // if(ImGui::Button("Negative / Inversion")) {
      //   m_PostProcessMode = PostProcessMode::Inversion;
      // }
      // if(ImGui::Button("Grayscale")) {
      //   m_PostProcessMode = PostProcessMode::Grayscale;
      // }
      // if(ImGui::Button("Kernel")) {
      //   m_PostProcessMode = PostProcessMode::Kernel;
      // }
      // if(ImGui::Button("Blur")) {
      //   m_PostProcessMode = PostProcessMode::Blur;
      // }
      // if(ImGui::Button("Edge Detection")) {
      //   m_PostProcessMode = PostProcessMode::EdgeDetection;
      // }



    }

    
  };



  template <typename... Tests>
  class TestMenu {

    GLFWwindow* window = nullptr;

    static_assert(sizeof...(Tests) != 0, "Cannot create a test menu with zero tests");

    const std::size_t MenuHome{ std::numeric_limits<std::size_t>::max() };
    std::size_t CurrentTest{ MenuHome };

    std::tuple<std::optional<Tests>...> tests;


    template <std::size_t... indexes>
    void internal_OnOpenGLRender(std::index_sequence<indexes...>) {
      //((CurrentTest == indexes ? std::get<indexes>(tests)->OnOpenGLRender() : void()), ...);
      
      ((CurrentTest == indexes ? 
        [&]
        {
          if constexpr (requires { std::get<indexes>(tests)->OnOpenGLRender(); })
          {
            std::get<indexes>(tests)->OnOpenGLRender();
          } 
          else 
          {
            void();
          }
        }()
        
        : void()), ...
      );
    
    
    }

    template <std::size_t... indexes>
    void internal_OnImGuiRender(std::index_sequence<indexes...>) {
      //((CurrentTest == indexes ? std::get<indexes>(tests)->OnImGuiRender() : void()), ...);
      
      ((CurrentTest == indexes ? 
        [&]
        {
          if constexpr (requires { std::get<indexes>(tests)->OnImGuiRender(); })
          {
            std::get<indexes>(tests)->OnImGuiRender();
          } 
          else 
          {
            void();
          }
        }()
        
        : void()), ...
      );
    
    }

    template <std::size_t... indexes>
    void internal_processInput(std::index_sequence<indexes...>) {
      ((CurrentTest == indexes ? 
        [&]
        {
          if constexpr (requires { std::get<indexes>(tests)->processInput(); })
          {
            std::get<indexes>(tests)->processInput();
          } 
          else 
          {
            void();
          }
        }()
        
        : void()), ...
      );
    }

    template <std::size_t... indexes>
    void internal_MenuRender(std::index_sequence<indexes...>) {
      (
        (
          ImGui::Button(Tests::NameString.data())
          ? (CurrentTest = indexes, std::get<indexes>(tests).emplace(window), void())
          : void()
          ),
        ...
        );
    }

    void RenderMenu() {
      internal_MenuRender(std::index_sequence_for<Tests...>{});
    }

    template <std::size_t... indexes>
    void internal_current_obj_destruction(std::index_sequence<indexes...>) {
      (
        (
          CurrentTest == indexes
          ? (std::get<indexes>(tests).reset(), void())
          : void()
          ),
        ...
        );
    }


  public:
    TestMenu(GLFWwindow* window)
    : window(window)
    {
      //CurrentTest = 0;
    }

    void OnOpenGLRender() {
      if (CurrentTest != MenuHome) {
        internal_OnOpenGLRender(std::index_sequence_for<Tests...>{});
      }
      else {
        VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 1.f));
        VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      }
    }



    void OnImGuiRender() {
      if (CurrentTest != MenuHome) {
        if (ImGui::Button("< Back")) {


          internal_current_obj_destruction(std::index_sequence_for<Tests...>{});
          CurrentTest = MenuHome;
        }
        internal_OnImGuiRender(std::index_sequence_for<Tests...>{});
      }
      else {
        RenderMenu();
      }

    }


    void processInput() {
      if (CurrentTest != MenuHome) {
        internal_processInput(std::index_sequence_for<Tests...>{});
      }
      else {
        VALIDATE_GL_(glClearColor(0.1f, 0.1f, 0.1f, 1.f));
        VALIDATE_GL_(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));

      }
    }

  };
}