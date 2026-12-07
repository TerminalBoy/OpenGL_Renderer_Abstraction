#pragma once
#include <iostream>
#include <cstddef>
#include <array>
#include <cassert>
#include <fstream>
#include <string>
#include <utility>
#include <iterator>
#include <memory>
#include <filesystem>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <unordered_map>
#include "../../../dependencies/stb_image/include/stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// for imgui integration with camera
#include <imgui.h>

//assimp
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

static bool PrintGLErrors = true; // just a temporary solution, will look forward to encapsulate or find a better architecture

void DisableGLErrorPrinting(){
  PrintGLErrors = false;
}

void EnableGLErrorPrinting(){
  PrintGLErrors = true;
}


void clear_gl_errors() {
  while (glGetError() != GL_NO_ERROR) {}
}

void log_gl_errors(const char* expression, std::size_t line, const char* file_name) {

  int error_code = glGetError();
  bool loop_ran = false;

  while (error_code != GL_NO_ERROR) {
    if (PrintGLErrors)
      std::cout << "OpenGL Error on: " << expression
        << "\nBreakpoint trigger:"
        << "\nAt line: " << line
        << "\nFile: " << file_name
        << "\nError Code: " << error_code;
    
        error_code = glGetError();
    loop_ran = true;

  }

  if (loop_ran) void(); // [!!!!! CRITICAL !!!!!] 
  //PLEASE ADD A DEBUG BREAK, MAY BE A MACRO FOR DIFFERNT COMPILERS 
  // some opengl error occured // check call stack and terminal
}

#define VALIDATE_GL_(expr_gl) do {                             \
clear_gl_errors();								                             \
expr_gl;                                                       \
log_gl_errors(#expr_gl, __LINE__, __FILE__);                   \
} while(0)


#define ENABLE_FORCE_DRAW_OVER_EVERYTHING_ \
VALIDATE_GL_(glDisable(GL_BLEND));         \
VALIDATE_GL_(glDisable(GL_DEPTH_TEST));    


#define DISABLE_FORCE_DRAW_OVER_EVERYTHING_ \
VALIDATE_GL_(glEnable(GL_BLEND));         \
VALIDATE_GL_(glEnable(GL_DEPTH_TEST));    

#define DEFAULT_GL_BLENDING_                 \
VALIDATE_GL_(glBlendEquation(GL_FUNC_ADD));  \
VALIDATE_GL_(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

std::filesystem::path normalize_windows_linux_path(std::string path){
  for (std::size_t i{}; i < path.size(); ++i) {
    if (path[i] == '\\'){
      path[i] = '/';
    }
  }
  return std::filesystem::path(path).lexically_normal();
}


namespace ShaderInput {

  bool ReadFromFile(const std::string& path, std::string& destination_string) {
    std::ifstream shader_file(path);

    if (!shader_file) {
      std::cout << "Error Opening file: " << path << std::endl;
      assert(0);
      return false;
    }

    std::string line;

    while (std::getline(shader_file, line)) {
      destination_string += line + '\n';
    }

    return true;
  }

}

class Camera {
  GLFWwindow* window;
  bool take_input = false;
  bool drag_style_camera = false;

  bool left_click_pressed = false;
  float sensitivity = 0.08f;
  bool ImGui_shared_mouse = false;
  bool ImGui_shared_keyboard = false;
  ImGuiIO& ImGui_io;

  public:
  float pitch{};
  float yaw{-90.f};
  float lastX;
  float lastY;

  glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
  glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
  glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
  

  float deltaTime{};
  float lastFrame{};


  private:
  bool firstmouse = false;

  public:
  
  Camera(GLFWwindow* window)
  : window(window), 
    ImGui_io(ImGui::GetIO())
  {

    glfwSetWindowUserPointer(window, this); // set the current camera object as the window user pointer

    int window_width{};
    int window_height{};

    glfwGetWindowSize(window, &window_width, &window_height);

    lastX = static_cast<float>(window_width) / 2.f;
    lastY = static_cast<float>(window_height) / 2.f;

  }

  ~Camera(){
    glfwSetWindowUserPointer(window, nullptr); // set nullptr as the window user pointer

  }



  void ProcessInput(double xpos, double ypos){
    if (!take_input) return;
    if (ImGui_shared_mouse && ImGui_io.WantCaptureMouse) return;
    if (drag_style_camera) {
      if (!left_click_pressed && glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT))
      {
        firstmouse = true;
        left_click_pressed = true;
      }

      if (left_click_pressed && !glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT))
      {
        left_click_pressed = false;
      }

      if (!left_click_pressed) return;
    }
    
    if (firstmouse){
    lastX = xpos;
    lastY = ypos;
    firstmouse = false;
    return;
    }

    float xoffset;
    float yoffset;

    if (drag_style_camera) {
      xoffset = lastX - xpos ;
      yoffset = ypos - lastY;
    } else {
      xoffset = xpos - lastX;
      yoffset = lastY - ypos; // reversed: y ranges bottom to top
    }
    
    
    lastX = xpos;
    lastY = ypos;
    
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;
    if (pitch > 89.0f)
      pitch = 89.0f;
    if (pitch < -89.0f)
      pitch = -89.0f;
  }

  void SetCameraEnabled(){
    firstmouse = true;
    take_input = true;
  }
  
  void SetCameraDisabled(){
    firstmouse = false; // only set to false for understanding and clarity
    // is set to false by mouse_callback
    take_input = false;
  }

  void SetCursorVisible() {
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
  }

  void SetCursorInvisible(){
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); // disabling cursor... not camera
  }

  void SetDragStyleCamera(){
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    SetCursorVisible();
    drag_style_camera = true;
  }

  void SetMouseSharedWithImGui(){
    ImGui_shared_mouse = true;
  }

  void SetKeyboardSharedWithImGui(){
    ImGui_shared_keyboard = true;
  }

  glm::vec3 GetPosition(){
    return cameraPos;
  }

  void OnOpenGLRender(){ // to be ivoked everyframe
    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
    
  }

  glm::mat4 GetViewMatrix() { // to be invoked everyframe
    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(direction);

    return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
  }

  void predefined_generic_WASD_control(){
    if (!take_input) return;
    if (ImGui_shared_keyboard && ImGui_io.WantCaptureKeyboard) return;
    const float cameraSpeed = deltaTime * 3.0f; // adjust accordingly
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
      cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
      cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
      cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
      cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    
    if (!drag_style_camera && glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){ 
      SetCameraDisabled();
      SetCursorVisible();
    }

    // SetCameraMode(glfw_window, false);

    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
      cameraPos.y += cameraSpeed;
    
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
      cameraPos.y -= cameraSpeed;
    
    
  }

  void CameraDisablingKey_control(){
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
      SetCameraDisabled();
      SetCursorVisible();
    }
  }


};




void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
  glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos){
  
  if (glfwGetWindowUserPointer(window))
  static_cast<Camera*>(glfwGetWindowUserPointer(window))->ProcessInput(xpos, ypos);


  // if (firstmouse){
  //   lastX = xpos;
  //   lastY = ypos;
  //   firstmouse = false;
  //   return;
  // }

  // float xoffset = xpos - lastX;
  // float yoffset = lastY - ypos; // reversed: y ranges bottom to top
  // lastX = xpos;
  // lastY = ypos;
  // const float sensitivity = 0.08f;
  // xoffset *= sensitivity;
  // yoffset *= sensitivity;

  // yaw += xoffset;
  // pitch += yoffset;
  // if(pitch > 89.0f)
  // pitch = 89.0f;
  // if(pitch < -89.0f)
  // pitch = -89.0f;
  // //========================
  // std::cout << "Pitch: " << pitch << std::endl;
  // std::cout << "Yaw  : " << yaw << std::endl;


}



void processInput(GLFWwindow* window) {
  //if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    //glfwSetWindowShouldClose(window, true);
  //}
}

unsigned int CreateShader(unsigned int shader_type_gl, char const* const* const shader_src_string_array, unsigned int src_count) {
  unsigned int shader;
  shader = glCreateShader(shader_type_gl);

  VALIDATE_GL_(glShaderSource(shader, src_count, shader_src_string_array, nullptr));
  VALIDATE_GL_(glCompileShader(shader));

  int success;
  char infolog[512];
  VALIDATE_GL_(glGetShaderiv(shader, GL_COMPILE_STATUS, &success));

  if (!success) {
    VALIDATE_GL_(glGetShaderInfoLog(shader, 512, nullptr, infolog));
    std::cout << "Error compiling shader: \n" << infolog << std::endl;
    std::cout << "The Shader: \n\n " << *shader_src_string_array << std::endl << std::endl; 
  }

  return shader;
}

unsigned int CreateShaderProgram(unsigned int VertexShader, unsigned int FragmentShader) {
  unsigned int ShaderProgram;
  ShaderProgram = glCreateProgram();

  VALIDATE_GL_(glAttachShader(ShaderProgram, VertexShader));
  VALIDATE_GL_(glAttachShader(ShaderProgram, FragmentShader));
  VALIDATE_GL_(glLinkProgram(ShaderProgram));

  int success;
  char infolog[512];

  VALIDATE_GL_(glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &success));
  if (!success) {
    VALIDATE_GL_(glGetProgramInfoLog(ShaderProgram, 512, nullptr, infolog));
    std::cout << "Error linking : \n" << infolog << std::endl;
    return 0;
  }

  VALIDATE_GL_(glDetachShader(ShaderProgram, VertexShader));
  VALIDATE_GL_(glDetachShader(ShaderProgram, FragmentShader));
  
  return ShaderProgram;
}


class FrameBuffer {
  unsigned int FBO{};
  public:

  // not copyable

  FrameBuffer(const FrameBuffer& other) = delete;
  FrameBuffer operator=(const FrameBuffer& other) = delete;

  FrameBuffer(FrameBuffer&& other) noexcept 
  : FBO(std::exchange(other.FBO, 0))
  {

  }

  FrameBuffer& operator=(FrameBuffer&& other) noexcept {
    if (this != &other) {
      VALIDATE_GL_(glDeleteFramebuffers(1, &FBO)); // delete current as another will be assigned
      FBO = std::exchange(other.FBO, 0);
    }
    return *this;
  }

  FrameBuffer() {
    VALIDATE_GL_(glGenFramebuffers(1, &FBO));
    //Bind();
  }

  ~FrameBuffer() {
    VALIDATE_GL_(glDeleteFramebuffers(1, &FBO));
  }

  void Bind(){
    VALIDATE_GL_(glBindFramebuffer(GL_FRAMEBUFFER, FBO));
  }

  void UnBind(){
    VALIDATE_GL_(glBindFramebuffer(GL_FRAMEBUFFER, 0));
  }


};

class RenderBuffer {
  private:
  unsigned int _id{};

  public:

  // make non colyable
  RenderBuffer(const RenderBuffer& other) = delete;
  RenderBuffer operator=(const RenderBuffer& other) = delete;

  // make move only

  RenderBuffer(RenderBuffer&& other) 
  : _id(std::exchange(other._id, 0))
  {}

  RenderBuffer& operator=(RenderBuffer&& other){
    if (this != &other){
      VALIDATE_GL_(glDeleteRenderbuffers(1, &_id)); // delete current render buffer as it will be swapped with new 
      _id = std::exchange(other._id, 0);
    }
    return *this;
  }

  RenderBuffer(){
    VALIDATE_GL_(glGenRenderbuffers(1, &_id));
  }

  ~RenderBuffer(){
    VALIDATE_GL_(glDeleteRenderbuffers(1, &_id));
  }

  unsigned int GetId(){
    return _id;
  }

  void Bind(){
    VALIDATE_GL_(glBindRenderbuffer(GL_RENDERBUFFER, _id));
  }
  
  void UnBind(){
    VALIDATE_GL_(glBindRenderbuffer(GL_RENDERBUFFER, 0));
  }

  
  void AllocateOnlyStorage(std::int32_t width, std::int32_t height, GLenum COMPONENT) { 
    //Bind();
    VALIDATE_GL_(glRenderbufferStorage(GL_RENDERBUFFER, COMPONENT, width, height));
    //UnBind();
  }

};

class VertexArray {
private:
  unsigned int VAO{0};
public:
  
  VertexArray() {
    VALIDATE_GL_(glGenVertexArrays(1, &VAO));
  }
  
  //not copyable
  VertexArray(const VertexArray& other) = delete;
  VertexArray& operator=(const VertexArray& other) = delete;

  VertexArray(VertexArray&& other) noexcept
  : VAO(std::exchange(other.VAO, 0))
  {
  }

  VertexArray& operator=(VertexArray&& other) noexcept {  
    if (this != &other){
      VALIDATE_GL_(glDeleteVertexArrays(1, &VAO)); // delete the current vertex array in destination obj
      VAO = std::exchange(other.VAO, 0);
    }
    return *this;
  }
  
  ~VertexArray(){
    VALIDATE_GL_(glDeleteVertexArrays(1, &VAO));
  }


  void bind() const {
    VALIDATE_GL_(glBindVertexArray(VAO));
  }

  void Unbind() const {
    VALIDATE_GL_(glBindVertexArray(0));
  }

  static void UnbindAll(){
    VALIDATE_GL_(glBindVertexArray(0));
  }



  void push_arrtib_pointer(std::size_t index, std::size_t element_count_per_vertex_arrtib, unsigned int type_type_GLenum,
    int normalise, std::size_t stride_size_bytes, std::size_t vertex_element_offset_size_bytes) {
    VALIDATE_GL_(glVertexAttribPointer(

      index, element_count_per_vertex_arrtib, type_type_GLenum, normalise, stride_size_bytes, reinterpret_cast<void*>(vertex_element_offset_size_bytes)

    ));

  }
  
  void enable(std::size_t index) {
    VALIDATE_GL_(glEnableVertexAttribArray(index));
  }

  unsigned int id() const{
    return VAO;
  }

};

class VertexBuffer {
private:
  unsigned int VBO{0};
public:
  
  VertexBuffer() {
    VALIDATE_GL_(glGenBuffers(1, &VBO));
  }
  //not copyable
  VertexBuffer(const VertexBuffer& other) = delete;
  VertexBuffer& operator=(const VertexBuffer& other) = delete;

  VertexBuffer(VertexBuffer&& other) noexcept
  : VBO(std::exchange(other.VBO, 0))
  {}

  VertexBuffer& operator=(VertexBuffer&& other) noexcept {
    if (this != &other){
      VALIDATE_GL_(glDeleteBuffers(1, &VBO)); // delete destination obj vertex buffer
      VBO = std::exchange(other.VBO, 0);
    }
    return *this;
  }

  ~VertexBuffer(){
    VALIDATE_GL_(glDeleteBuffers(1, &VBO));
  }

  void bind(unsigned int target_type_GLenum) {
    VALIDATE_GL_(glBindBuffer(target_type_GLenum, VBO));
  }
  
  template <typename T, std::size_t buffer_size>
  void set_data(unsigned int target_type_GLenum, const std::array<T, buffer_size>& buffer, unsigned int usage_type_GLenum) {
    VALIDATE_GL_(glBufferData(target_type_GLenum, sizeof(T) * buffer_size, buffer.data(), usage_type_GLenum));
  }

  void set_data(unsigned int target_type_GLenum, std::size_t buffer_size_bytes, void* buffer_start, unsigned int usage_type_GLenum){
    VALIDATE_GL_(glBufferData(target_type_GLenum, buffer_size_bytes, buffer_start, usage_type_GLenum));
  }

  unsigned int id() const{
    return VBO;
  }
};

class ShaderVertex {

private:
  unsigned int _id{0};

public:
  ShaderVertex(){
  }

  //not copyable
  ShaderVertex(const ShaderVertex& other) = delete;
  ShaderVertex& operator=(const ShaderVertex& other) = delete;

  ShaderVertex(ShaderVertex&& other) noexcept
  : _id(std::exchange(other._id, 0))
  {}
  
  ShaderVertex& operator=(ShaderVertex&& other) noexcept
  {
    if (this != &other){
      VALIDATE_GL_(glDeleteShader(_id)); // delete destination objects previous shader
      _id = std::exchange(other._id, 0);
    }
    return *this;

  }

  ~ShaderVertex(){
    VALIDATE_GL_(glDeleteShader(_id));
  }
  
  
  ShaderVertex(const char* const* const shader_src_string_array, std::size_t str_array_size = 1) {
    assert(str_array_size <= 1 && "More than 1 element in array of const char* is not yet supported in shader compilation");
    _id = CreateShader(GL_VERTEX_SHADER, shader_src_string_array, str_array_size);
  }

  ShaderVertex(std::filesystem::path VertexShaderPath){
    //assert(str_array_size <= 1 && "More than 1 element in array of const char* is not yet supported in shader compilation");
    std::string lexical_normal_path = VertexShaderPath.lexically_normal().string();
    std::string src;
    
    ShaderInput::ReadFromFile(lexical_normal_path, src);
    
    const char* src_c_str = src.c_str();
    const char** src_c_str_array = &src_c_str;

    _id = CreateShader(GL_VERTEX_SHADER, src_c_str_array, 1);
  }

  void CompileShader_seperately(const char* const* const shader_src_string_array, std::size_t str_array_size) {
    assert(_id == 0 && "id already has a compiled shader");
    _id = CreateShader(GL_VERTEX_SHADER, shader_src_string_array, str_array_size);
  }


  unsigned int id() const{
    return _id;
  }
};

class ShaderFragment {

private:
  unsigned int _id{0};

public:
  ShaderFragment() {
  }

  // not copyable
  ShaderFragment(const ShaderFragment& other) = delete;
  ShaderFragment& operator=(const ShaderFragment& other) = delete;

  ShaderFragment(ShaderFragment&& other) noexcept 
  : _id(std::exchange(other._id, 0))
  {
  }

  ShaderFragment& operator=(ShaderFragment&& other) noexcept {
    if (this != &other) {
      VALIDATE_GL_(glDeleteShader(_id)); // delete destination objects shader
      _id = std::exchange(other._id, 0);
    }
    return *this;
  }

  ~ShaderFragment(){
    VALIDATE_GL_(glDeleteShader(_id));
  }

  ShaderFragment(const char* const* const shader_src_string_array, std::size_t str_array_size = 1) {
    assert(str_array_size <= 1 && "More than 1 element in array of const char* is not yet supported in shader compilation");
    _id = CreateShader(GL_FRAGMENT_SHADER, shader_src_string_array, str_array_size);
  }

  ShaderFragment(std::filesystem::path VertexShaderPath){
    //assert(str_array_size <= 1 && "More than 1 element in array of const char* is not yet supported in shader compilation");
    std::string lexical_normal_path = VertexShaderPath.lexically_normal().string();
    std::string src;
    
    ShaderInput::ReadFromFile(lexical_normal_path, src);
    
    const char* src_c_str = src.c_str();
    const char** src_c_str_array = &src_c_str;

    _id = CreateShader(GL_FRAGMENT_SHADER, src_c_str_array, 1);
  }

  void CompileShader_seperately(const char* const* const shader_src_string_array, std::size_t str_array_size) {
    assert(_id == 0 && "id already has a compiled shader");
    _id = CreateShader(GL_FRAGMENT_SHADER, shader_src_string_array, str_array_size);
  }

  unsigned int id() const{
    return _id;
  }
};

class ElementBuffer {
private:
  unsigned int EBO{0};

public:
  ElementBuffer() {
    VALIDATE_GL_(glGenBuffers(1, &EBO));
  }

  ElementBuffer(const ElementBuffer& other) = delete;
  ElementBuffer& operator=(const ElementBuffer& other) = delete;

  ElementBuffer(ElementBuffer&& other) noexcept
  : EBO(std::exchange(other.EBO, 0))
  {}

  ElementBuffer& operator=(ElementBuffer&& other) noexcept {
    if (this != &other){
      VALIDATE_GL_(glDeleteBuffers(1, &EBO)); // delete the destination object element/index buffer;
      EBO = std::exchange(other.EBO, 0);
    }
    return *this;
  } 

  ~ElementBuffer(){
    VALIDATE_GL_(glDeleteBuffers(1, &EBO));
  }

  template <typename T, std::size_t buffer_size>
  void set_data(unsigned int target_type_GLenum, const std::array<T, buffer_size>& buffer, unsigned int usage_type_GLenum) {
    VALIDATE_GL_(glBufferData(target_type_GLenum, sizeof(T) * buffer_size, buffer.data(), usage_type_GLenum));
  }
  
  void set_data(unsigned int target_type_GLenum, std::size_t buffer_size_bytes, void* buffer_start, unsigned int usage_type_GLenum){
    VALIDATE_GL_(glBufferData(target_type_GLenum, buffer_size_bytes, buffer_start, usage_type_GLenum));
  }


  void bind() {
    VALIDATE_GL_(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO));
  }

  unsigned int id() const {
    return EBO;
  }
}; 

class ShaderProgram {
private:
  unsigned int _id{0};
  std::unordered_map<std::string, int> uniform_location_cache;
  std::unordered_map<std::string, int> nonexistent_uniform_reported;
  bool m_ignore_nonexistent_uniform = false;

public:

  ShaderProgram() {

  }

  //non copyable
  ShaderProgram(const ShaderProgram& other) = delete;
  ShaderProgram& operator=(const ShaderProgram& other) = delete;


  ShaderProgram(ShaderProgram&& other) noexcept 
  : _id(std::exchange(other._id, 0)),
    uniform_location_cache(std::move(other.uniform_location_cache)),
    nonexistent_uniform_reported(std::move(other.nonexistent_uniform_reported)),
    m_ignore_nonexistent_uniform(std::exchange(other.m_ignore_nonexistent_uniform, false))
  {
  }

  ShaderProgram& operator=(ShaderProgram&& other) noexcept {
    if (this != & other) {
      VALIDATE_GL_(glDeleteProgram(_id)); // delete the shader program of the destination object
      _id = std::exchange(other._id, 0);
      uniform_location_cache = std::move(other.uniform_location_cache);
      nonexistent_uniform_reported = std::move(other.nonexistent_uniform_reported);
      m_ignore_nonexistent_uniform = std::exchange(other.m_ignore_nonexistent_uniform, false);
    }
    return *this;
  }

  ~ShaderProgram(){
    VALIDATE_GL_(glDeleteProgram(_id));
  }

  ShaderProgram(const ShaderVertex& VertexShader, const ShaderFragment& FragmentShader) {
    _id = CreateShaderProgram(VertexShader.id(), FragmentShader.id());
  }

  ShaderProgram(const std::filesystem::path& VertexShaderPath, const std::filesystem::path& FragmentShaderPath){
    ShaderVertex vertex_shader(VertexShaderPath.string());
    ShaderFragment fragment_shader(FragmentShaderPath.string());
    _id = CreateShaderProgram(vertex_shader.id(), fragment_shader.id());
  }

  private:
  void CreateProgram_seperately(const ShaderVertex& VertexShader, const ShaderFragment& FragmentShader) {
    assert(_id == 0 && "_id already containts a different shader program");
    _id = CreateShaderProgram(VertexShader.id(), FragmentShader.id());
  }
  public:

  void Bind() {
    VALIDATE_GL_(glUseProgram(_id));
  }

  void UnBind() {
    VALIDATE_GL_(glUseProgram(0));
  }

  unsigned int id() {
    return _id;
  }

  void SetUniform1i(const std::string& uniform_name, int v0) {
    VALIDATE_GL_(glUniform1i(GetUniformLocation(uniform_name), v0));
  }

  void SetUniform2i(const std::string& uniform_name, int v0, int v1) {
    VALIDATE_GL_(glUniform2i(GetUniformLocation(uniform_name), v0, v1));
  }

  void SetUniform3i(const std::string& uniform_name, int v0, int v1, int v2) {
    VALIDATE_GL_(glUniform3i(GetUniformLocation(uniform_name), v0, v1, v2));
  }

  void SetUniform4i(const std::string& uniform_name, int v0, int v1, int v2, int v3) {
    VALIDATE_GL_(glUniform4i(GetUniformLocation(uniform_name), v0, v1, v2, v3));
  }



  void SetUniform1f(const std::string& uniform_name, float v0) {
    VALIDATE_GL_(glUniform1f(GetUniformLocation(uniform_name), v0));
  }

  void SetUniform2f(const std::string& uniform_name, float v0, float v1) {
    VALIDATE_GL_(glUniform2f(GetUniformLocation(uniform_name), v0, v1));
  }

  void SetUniform3f(const std::string& uniform_name, float v0, float v1, float v2) {
    VALIDATE_GL_(glUniform3f(GetUniformLocation(uniform_name), v0, v1, v2));
  }

  void SetUniform4f(const std::string& uniform_name, float v0, float v1, float v2, float v3) {
    VALIDATE_GL_(glUniform4f(GetUniformLocation(uniform_name), v0, v1, v2, v3));
  }


  void SetUniformMat4f(const std::string& uniform_name, const glm::mat4& matrix) {
    VALIDATE_GL_(glUniformMatrix4fv(GetUniformLocation(uniform_name), 1, GL_FALSE, &matrix[0][0]));
  } 
  
  void SetUniformVec3f(const std::string& uniform_name, const glm::vec3& vec3) {
    VALIDATE_GL_(glUniform3f(GetUniformLocation(uniform_name), vec3.x, vec3.y, vec3.z ));
  }

  void SetIgnoreNonExistentUniform(bool true_or_false){
    m_ignore_nonexistent_uniform = true_or_false;
  }

private:

  int GetUniformLocation(const std::string name) {
    if (uniform_location_cache.find(name) != uniform_location_cache.end()) {
      return uniform_location_cache[name];
    }
    
    int uniform_location{};
    VALIDATE_GL_(uniform_location = glGetUniformLocation(_id, name.c_str()));
    if (uniform_location == -1) {
      
      if (!m_ignore_nonexistent_uniform){
        std::cout << "\n \n \n \n !!!!!!!!!!!! Uniform " << name << " does not exist \n \n \n \n";
        assert(0);
      } else {
        if (nonexistent_uniform_reported.find(name) == nonexistent_uniform_reported.end() ||
            nonexistent_uniform_reported[name] == false) {// not yet reported
          std::cout << "Ignored non existent uniform: " << name << std::endl;
          nonexistent_uniform_reported[name] = true;
        }
      }
    }
    else {
      uniform_location_cache[name] = uniform_location;
    }

    return uniform_location;
  }
};

class Texture {
private:
  //unsigned int _id;
  std::string filepath;
  //std::string type;
  std::int32_t width;
  std::int32_t height;
  std::int32_t bits_per_pixel;
  
  unsigned char* local_buffer;


public:
  unsigned int _id;
  std::string type;

  Texture()
  : _id(0), filepath(""), width(0), height(0), bits_per_pixel(0),  local_buffer(nullptr) 
  {
    VALIDATE_GL_(glGenTextures(1, &_id));
  }

  Texture(const std::string& path) 
    : _id(0), filepath(normalize_windows_linux_path(path).string()), width(0), height(0), bits_per_pixel(0),  local_buffer(nullptr)
  {
    VALIDATE_GL_(glGenTextures(1, &_id));
    SetFile(path);
  }

  Texture(const std::string& path, const std::string& type) 
    : _id(0), filepath(normalize_windows_linux_path(path).string()), width(0), height(0), bits_per_pixel(0),  local_buffer(nullptr), type(type)
  {
    VALIDATE_GL_(glGenTextures(1, &_id));
    SetFile(path);
  }

  // not copyable
  Texture(const Texture& other) = delete;
  Texture& operator=(const Texture& other) = delete;

  Texture(Texture&& other) noexcept 
  : _id(std::exchange(other._id, 0)),
    filepath(std::exchange(other.filepath, "")),
    width(std::exchange(other.width, 0)),
    height(std::exchange(other.height, 0)),
    bits_per_pixel(std::exchange(other.bits_per_pixel, 0)),
    local_buffer(std::exchange(other.local_buffer, nullptr)),
    type(std::exchange(other.type, ""))
  {

  }

  Texture& operator=(Texture&& other) noexcept 
  {
    if (this != &other){
      VALIDATE_GL_(glDeleteTextures(1, &_id)); // delete the current texture as it will leak  
      _id = std::exchange(other._id, 0);
      filepath = std::exchange(other.filepath, "");
      width = std::exchange(other.width, 0);
      height = std::exchange(other.height, 0);
      bits_per_pixel = std::exchange(other.bits_per_pixel, 0);
      local_buffer = std::exchange(other.local_buffer, nullptr);
      type = std::exchange(other.type, "");
    }
    return *this;
  }


  ~Texture() {
    VALIDATE_GL_(glDeleteTextures(1, &_id));
  }

  void SetFile(const std::string& path){
    std::string lexical_path = normalize_windows_linux_path(path).string();
    stbi_set_flip_vertically_on_load(1);
    local_buffer = stbi_load(lexical_path.c_str(), &width, &height, &bits_per_pixel, 4);

    if (!local_buffer){
      std::cerr << "Failed to load texture in stbi_image :" << lexical_path << std::endl;
      assert(0);
    }

    
    VALIDATE_GL_(glBindTexture(GL_TEXTURE_2D, _id));
    
    // prameters, set once, global. Not attached to the texture handle

    VALIDATE_GL_(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
    VALIDATE_GL_(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
    VALIDATE_GL_(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
    VALIDATE_GL_(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));
    // ==========================================================================


    VALIDATE_GL_(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, local_buffer));
    
    //VALIDATE_GL_(glBindTexture(GL_TEXTURE_2D, 0));
    
    if (local_buffer) {
      stbi_image_free(local_buffer);
      local_buffer = nullptr;
      
      std::cout << "Texture: " << lexical_path << " [" <<  width << "x" << height << "] | Decoded RGBA: " 
      << (static_cast<double>(width) * static_cast<double>(height)  * 4.0) / static_cast<double>(1024*1024) << " MiB \n";

    }

  }

  void AllocateOnlyStorage(std::int32_t width, std::int32_t height){
    //if (_id != 0) return; // already has a texture allocated

    Explicit_Bind_Only();
    DefaultParams();

    VALIDATE_GL_(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr));
    //UnBind();
  }

  void AllocateOnlyStorage_RGBA16F(std::int32_t width, std::int32_t height){
    //if (_id != 0) return; // already has a texture allocated

    Explicit_Bind_Only();
    DefaultParams();

    VALIDATE_GL_(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr));
    //UnBind();
  }

  void AllocateOnlyStorage_DEPTH24STENCIL8(std::int32_t width, std::int32_t height){
    //if (_id != 0) return; // already has a texture allocated

    Explicit_Bind_Only();
    DefaultParams();

    VALIDATE_GL_(glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH24_STENCIL8, width, height, 0, GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8, nullptr));
    //UnBind();
  }

  void DefaultParams() {
    VALIDATE_GL_(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
    VALIDATE_GL_(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
    VALIDATE_GL_(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
    VALIDATE_GL_(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));
  }

  void Explicit_Bind_Only() {
    VALIDATE_GL_(glBindTexture(GL_TEXTURE_2D, _id));
  }

  void Bind(unsigned int slot = 0) {	
    
    VALIDATE_GL_(glActiveTexture(GL_TEXTURE0 + slot));
    VALIDATE_GL_(glBindTexture(GL_TEXTURE_2D, _id));

  }

  void UnBind() {
    VALIDATE_GL_(glBindTexture(GL_TEXTURE_2D, 0));
  }

  static void UnBindAll() {
    VALIDATE_GL_(glBindTexture(GL_TEXTURE_2D, 0));
  }

  unsigned int GetId(){
    return _id;
  }

};

class CubeMap {
private:
  unsigned int _id{};
  
  std::array<std::filesystem::path, 6> FacesPath;
  unsigned char* local_buffer{nullptr};
  std::int32_t width{};
  std::int32_t height{};
  std::int32_t bits_per_pixel{};

public:
  // not copyable
  CubeMap(const CubeMap& other) = delete;
  CubeMap& operator=(const CubeMap& other) = delete;

  CubeMap(CubeMap&& other) noexcept
    :  
    _id(std::exchange(other._id, 0)),
    FacesPath(std::move(other.FacesPath)),
    local_buffer(std::exchange(other.local_buffer, nullptr)),
    width(std::exchange(other.width, 0)),
    height(std::exchange(other.height, 0)),
    bits_per_pixel(std::exchange(other.bits_per_pixel, 0))
  {

  }

  CubeMap& operator=(CubeMap&& other) {
    if (this != &other) {
      // delete the current object resources
      // ...
      VALIDATE_GL_(glDeleteTextures(1, &_id));  

      _id = std::exchange(other._id, 0);
      FacesPath = std::move(other.FacesPath);
      local_buffer = std::exchange(other.local_buffer, nullptr);
      width = std::exchange(other.width, 0);
      height = std::exchange(other.height, 0);
      bits_per_pixel = std::exchange(other.bits_per_pixel, 0);
    }
    return *this;
  }

  CubeMap(){
    VALIDATE_GL_(glGenTextures(1, &_id));
  }

  CubeMap(
          std::filesystem::path PositiveX, 
          std::filesystem::path NegativeX,

          std::filesystem::path PositiveY,
          std::filesystem::path NegativeY,

          std::filesystem::path PositiveZ,
          std::filesystem::path NegativeZ

          ) {
    VALIDATE_GL_(glGenTextures(1, &_id));
    Bind();
    SetFile(PositiveX, NegativeX, PositiveY, NegativeY, PositiveZ, NegativeZ);
    UnBind();
  }

  ~CubeMap(){
    UnBind();
    VALIDATE_GL_(glDeleteTextures(1, &_id));
  }

  void Bind(int slot = 0){
    VALIDATE_GL_(glActiveTexture(GL_TEXTURE0 + slot));
    VALIDATE_GL_(glBindTexture(GL_TEXTURE_CUBE_MAP, _id));
  }

  void UnBind(){
    VALIDATE_GL_(glBindTexture(GL_TEXTURE_CUBE_MAP, 0));
  }

  void SetFile
          (
          std::filesystem::path PositiveX, 
          std::filesystem::path NegativeX,

          std::filesystem::path PositiveY,
          std::filesystem::path NegativeY,

          std::filesystem::path PositiveZ,
          std::filesystem::path NegativeZ


          ) {

    FacesPath[0] = PositiveX;
    FacesPath[1] = NegativeX;

    FacesPath[2] = PositiveY;
    FacesPath[3] = NegativeY;
    
    FacesPath[4] = PositiveZ;
    FacesPath[5] = NegativeZ;

    for(std::size_t i{}; i < FacesPath.size(); ++i){
      std::string lexical_path = normalize_windows_linux_path(FacesPath[i]).string();

      stbi_set_flip_vertically_on_load(0); // no flipping for cubemap textures
      local_buffer = stbi_load(lexical_path.c_str(), &width, &height, &bits_per_pixel, 3);
      
      if (!local_buffer){
        std::cerr << "Failed to load texture in stbi_image :" << lexical_path << std::endl;
        assert("Failed to load texture in stbi_image :" && 0);
      }

      VALIDATE_GL_(glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, local_buffer));

      VALIDATE_GL_(glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
      VALIDATE_GL_(glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
      VALIDATE_GL_(glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
      VALIDATE_GL_(glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));
      VALIDATE_GL_(glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE));


      if (local_buffer) {
        stbi_image_free(local_buffer);
        local_buffer = nullptr;
      
        std::cout << "CubeMap Texture: " << lexical_path << " [" <<  width << "x" << height << "] | Decoded RGBA: " 
        << (static_cast<double>(width) * static_cast<double>(height)  * 4.0) / static_cast<double>(1024*1024) << " MiB \n";

      }

    }

  }



};

// making mesh abstractions

class Vertex {
  public:
  glm::vec3 position;
  glm::vec3 normal;
  glm::vec2 texcoordinates;

  Vertex(){}

  Vertex(glm::vec3 position, glm::vec3 normal, glm::vec2 texcoordinates) 
  : position(position), normal(normal), texcoordinates(texcoordinates)
  {}

  // not copyable for api consistency
  Vertex(const Vertex& other) = delete;
  Vertex& operator=(const Vertex& other) = delete;

  Vertex(Vertex&& other) noexcept
  : position(std::exchange(other.position, glm::vec3(0.f))),
    normal(std::exchange(other.normal, glm::vec3(0.f))),
    texcoordinates(std::exchange(other.texcoordinates, glm::vec2(0.f)))
  {}

  Vertex& operator=(Vertex&& other) noexcept {
    if (this != &other){
      position = std::exchange(other.position, glm::vec3(0.f));
      normal = std::exchange(other.normal, glm::vec3(0.f));
      texcoordinates = std::exchange(other.texcoordinates, glm::vec2(0.f));
    }
    return *this;
  }

  ~Vertex(){}

};

// struct Texture {};// already made
// Texture Handle to reuse textures
struct TextureHandle{
  std::string type;
  std::shared_ptr<Texture> resource;
  
};


class Mesh {
  // these are non copyable... please modify using refenrences
  VertexArray VAO;
  VertexBuffer VBO;
  ElementBuffer EBO;
  
  public:
  // mesh data
  std::vector<Vertex> m_vertices;
  std::vector<unsigned int> m_indices;
  std::vector<TextureHandle> m_textures;

  // not copyable
  Mesh(const Mesh& other) = delete;
  Mesh& operator=(const Mesh& other) = delete;

  Mesh(Mesh&& other) noexcept
  : VAO(std::move(other.VAO)),
    VBO(std::move(other.VBO)),
    EBO(std::move(other.EBO)),

    m_vertices(std::move(other.m_vertices)),
    m_indices(std::move(other.m_indices)),
    m_textures(std::move(other.m_textures))

  {
    // SetMesh(); already set from the original object
  }

  Mesh& operator=(Mesh&& other) noexcept{
    if (this != &other){
      VAO = std::move(other.VAO);
      VBO = std::move(other.VBO);
      EBO = std::move(other.EBO);

      m_vertices = std::move(other.m_vertices);
      m_indices = std::move(other.m_indices);
      m_textures = std::move(other.m_textures);
    }
    return *this;
  }

  Mesh(){}

  void UploadMesh(){
    SetMesh();
  }

  void PrepareDraw(ShaderProgram& BOUND_shader_program){
    unsigned int diffuse_count = 1;
    unsigned int specular_count = 1;

    for (std::size_t i{}; i < m_textures.size(); ++i){
      m_textures[i].resource->Bind(i);

      std::string number;
      std::string name = m_textures[i].type;
      std::string uniform_name;
      if (name == "texture_diffuse"){
        number = std::to_string(diffuse_count);
        diffuse_count++;
        uniform_name = name + number;
        BOUND_shader_program.SetUniform1i(uniform_name, i);
      } 
      
      else if (name == "texture_specular"){
        number = std::to_string(specular_count);
        specular_count++;
        uniform_name = name + number;
        BOUND_shader_program.SetUniform1i(uniform_name, i);
      }
      
    }

    
  }

  void Draw(){
    VAO.bind();
    VALIDATE_GL_(glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_indices.size()), GL_UNSIGNED_INT, 0));
    VAO.Unbind();
    Texture::UnBindAll();
  }

  private:

  void SetMesh(){
    VAO.bind();
    
    VBO.bind(GL_ARRAY_BUFFER);
    VBO.set_data(GL_ARRAY_BUFFER, sizeof(Vertex) * m_vertices.size(), m_vertices.data() ,GL_STATIC_DRAW);

    EBO.bind();
    EBO.set_data(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * m_indices.size(), m_indices.data(), GL_STATIC_DRAW);

    VAO.push_arrtib_pointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), offsetof(Vertex, position));
    VAO.push_arrtib_pointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), offsetof(Vertex, normal));
    VAO.push_arrtib_pointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), offsetof(Vertex, texcoordinates));

    VAO.enable(0);
    VAO.enable(1);
    VAO.enable(2);

    VALIDATE_GL_(glBindVertexArray(0)); // unbind the vao

  }

};

class Model {
  std::unordered_map<std::string, std::shared_ptr<Texture>> texture_cache;
  std::vector<Mesh> m_meshes;
  std::string directory;


  void loadModel(std::string path){
    // temporarily disable the opengl error reporting
    DisableGLErrorPrinting();

    std::cout << "[1] Before Assimp Import \n";
    
    Assimp::Importer import;
    const aiScene* scene = import.ReadFile(path, aiProcess_Triangulate /*| aiProcess_FlipUVs*/);
    
    std::cout << "[2] After Assimp Import \n";
    
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode){
      std::cout << "ERROR::ASSIMP:: " << import.GetErrorString() << std::endl;
      return;
    }

    directory = path.substr(0, path.find_last_of('/'));
    
    std::cout << "[3] Before Process Node \n";

    processNode(scene->mRootNode, scene);
    
    std::cout << "[4] After Process Node \n";
    std::cout << "[5] After Model Loading \n";
  }
  
  void processNode(aiNode* node, const aiScene* scene){
    static std::size_t recurse_depth{};
    
    std::cout << "  [RECURSION DEPTH : " << recurse_depth << "]" << std::endl;
    
    std::cout << "    -[Node] Meshes: " << node->mNumMeshes << std::endl;
    std::cout << "    -[Node] Children: " << node->mNumChildren << std::endl;
    
    for (std::size_t i{}; i < node->mNumMeshes; ++i){
      aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
      std::cout << "    -[Mesh " << node->mMeshes[i] << 
                   "] Vertices: " << mesh->mNumVertices << 
                   ", Faces: " << mesh->mNumFaces<< std::endl;
      

      std::cout << "    -[1] Before Process Mesh" << std::endl;
      
      m_meshes.emplace_back();
      processMesh(m_meshes.back(), mesh, scene);
      
      //m_meshes.push_back(processMesh(mesh, scene));
      std::cout << "    -[2] After Process Mesh" << std::endl;
      
    }
    recurse_depth++;
    for (std::size_t i{}; i < node->mNumChildren; ++i){
      processNode(node->mChildren[i], scene);   
    }
  }
  
  void processMesh(Mesh& destination_Meshobj, aiMesh* mesh, const aiScene* scene){

    for (std::size_t i{}; i < mesh->mNumVertices; ++i){
      Vertex vertex;
      // process vertex positions, normals and texture coordinates
      //[...]
      glm::vec3 vec;

      vec.x = mesh->mVertices[i].x;
      vec.y = mesh->mVertices[i].y;
      vec.z = mesh->mVertices[i].z;
      
      vertex.position = vec;


      vec.x = mesh->mNormals[i].x;
      vec.y = mesh->mNormals[i].y;
      vec.z = mesh->mNormals[i].z;
      
      vertex.normal = vec;
      
      if (mesh->mTextureCoords[0]){
        glm::vec2 tvec;
        
        tvec.x = mesh->mTextureCoords[0][i].x;
        tvec.y = mesh->mTextureCoords[0][i].y;
        vertex.texcoordinates = tvec;
      } else {
        vertex.texcoordinates = glm::vec2(0.0f);
      }

      destination_Meshobj.m_vertices.emplace_back(vertex.position, vertex.normal, vertex.texcoordinates);
    }
    // process indices
    // [...]
    for (std::size_t i{}; i < mesh->mNumFaces; ++i){
      aiFace face = mesh->mFaces[i];
      for (std::size_t j{}; j < face.mNumIndices; ++j){
        destination_Meshobj.m_indices.emplace_back(face.mIndices[j]);
      }
    }

    // process material

    // if (mesh->mMaterialIndex >= 0 ){
    // TEMPORARILY DISABLED
    if (mesh->mMaterialIndex < scene->mNumMaterials){
      
      // [...]

      aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
      
      loadMaterialTextures(destination_Meshobj ,material, aiTextureType_DIFFUSE, "texture_diffuse");
      
      loadMaterialTextures(destination_Meshobj, material, aiTextureType_SPECULAR, "texture_specular");
      
    }

    destination_Meshobj.UploadMesh();
    //return Mesh(std::move(vertices), std::move(indices), std::move(textures));

  }
  
  // [OK]
  void loadMaterialTextures(Mesh& destination_Meshobj, aiMaterial* material, aiTextureType texture_type, std::string type_name){

    for (std::size_t i{}; i < material->GetTextureCount(texture_type); ++i){
      aiString str;
      material->GetTexture(texture_type, i, &str);
      std::string path = directory + "/" + str.C_Str(); 
      // caching
      auto it = texture_cache.find(path); 

      if (it == texture_cache.end()) { // cache miss
        auto texture = std::make_shared<Texture>(path);

        it = texture_cache.emplace(path, std::move(texture)).first;
      } else { // cache hit
        std::cout << "Reusing Texture: " << path << std::endl;
      }

      // =========
      destination_Meshobj.m_textures.emplace_back(TextureHandle{.type = type_name, .resource = it->second});
    }

  }


  public:

  Model(std::string path){
    loadModel(path);
  }

  //not copyable
  Model(const Model& other) = delete;
  Model& operator=(const Model& other) = delete;

  // [OK]
  Model(Model&& other) noexcept
  : m_meshes(std::move(other.m_meshes)),
    directory(std::move(other.directory)),
    texture_cache(std::move(other.texture_cache))
  {}

  // [OK]
  Model& operator=(Model&& other) noexcept
  {
    if (this != &other){
      m_meshes = std::move(other.m_meshes);
      directory = std::move(other.directory);
      texture_cache = std::move(other.texture_cache);
    }
    return *this;
  }

  // [OK]
  void Draw(ShaderProgram& BOUND_shader_program){
    for (std::size_t i{}; i < m_meshes.size(); ++i){
      m_meshes[i].PrepareDraw(BOUND_shader_program);
      m_meshes[i].Draw();
    }
  }
  
  void DrawTransparent(ShaderProgram& BOUND_shader_program){
    VALIDATE_GL_(glDepthMask(GL_FALSE)); // disabling depth writing while drawing transparent models/meshes
    for (std::size_t i{}; i < m_meshes.size(); ++i){
      m_meshes[i].PrepareDraw(BOUND_shader_program);
      m_meshes[i].Draw();
    }
    VALIDATE_GL_(glDepthMask(GL_TRUE)); // enabling depth writing after drawing transparent models/meshes
  }


  glm::vec3 FindAABBcenter(){
    glm::vec3 MinBounds{std::numeric_limits<float>::max()}; //min bounds start from max
    glm::vec3 MaxBounds{std::numeric_limits<float>::lowest()}; //max bounds start from min
    // iterate over all the postion vertexes

    for(std::size_t i{}; i < m_meshes.size(); ++i){

      for(std::size_t j{}; j < m_meshes[i].m_vertices.size(); ++j){
        MinBounds = glm::min(MinBounds, m_meshes[i].m_vertices[j].position);
        MaxBounds = glm::max(MaxBounds, m_meshes[i].m_vertices[j].position);
      }

    }
    // AABB center formula [(P(max) + P(min)) / 2]
    return (MaxBounds + MinBounds) * 0.5f;
  }

};

