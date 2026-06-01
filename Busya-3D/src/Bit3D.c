// -------------------------------------------- //
// (c) MahBase 2025 - 2026                      //
// https://mahbase.by/                          //
//                                              //
// Проект Busya3D.                              //
// Распространение исходного кода данного       //
// проекта запрещено.                           //
//                                              //
// Вклад в этот исходный файл внесли:           //
// Кит [im@mahbase.by], (c) 2025, 2026          //
// -------------------------------------------- //

// Включить слои валидации (отладку Vulkan)
#define VALIDATION_LAYERS

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <vulkan/vulkan.h>
#include <ktx.h>

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include <math.h>

#include "IO.h"
#include "linmath.h"

#ifdef VALIDATION_LAYERS
const bool EnableValidationLayers = true;
#else
const bool EnableValidationLayers = false;
#endif

const char * GAMENAME = "Busya3D BUILD " __DATE__ " AT " __TIME__;

const int    WIDTH    = 1280;
const int    HEIGHT   = 720;

static int SDL_Width, SDL_Height;

// Свойства игрока
static float PlayerPosX = 10.0f;
static float PlayerPosY = 10.0f;
static float PlayerPosZ = 10.0f;
static float CamRotationX;
static float CamRotationY;

// Для событий
static bool  W_holding;
static bool  A_holding;
static bool  S_holding;
static bool  D_holding;
static bool  Space_holding;
static float CurFirstPosX;
static float CurFirstPosY;
static float CurChangedPosX;
static float CurChangedPosY;
static float CurPosToAddX;
static float CurPosToAddY;
static bool  isMouse1Down;
static bool  isMouse2Down;
static bool  isMenuCreateObjectOpened;

// Эти точки ставит игрок и на их положениях создается фигура
static vec3 From1SelectedPoint;
static vec3 From2SelectedPoint;

static int   EngineShaderStatus = 2; // 1 - Интро, 2 - Меню, 3 - Игра
//static int   MenuButtonSelected = 1;

// static float FPS = 60;

// Индексы семейства очередей
typedef struct
{
    // Команды рисования и отображения на разных видеокартах могут не совпадать
    uint32_t GraphicsFamily;
    uint32_t PresentFamily;

    // Проверим работоспособность команд в семействе очередей
    bool HasGraphicsFamily;
    bool HasPresentFamily;
} QueueFamilyIndices;

// Для работы с данными о swapchain (о буфере кадров)
typedef struct
{
    // Базовые требования swapchain (мин/макс разрешения изображения, число кадров)
    VkSurfaceCapabilitiesKHR Capabilities;

    // Для массивов
    uint32_t FormatsCount;
    uint32_t PresentModesCount;

    // Формат вывода кадров на экран, пикселей и цветовое пространство
    VkSurfaceFormatKHR* Formats;

    // Доступные режимы работы (как будут отправляться на вывод кадры, с сихронизацией или без)
    VkPresentModeKHR* PresentModes;
} SwapChainSupportDetails;

// Вершины
typedef struct
{
    vec2 Pos;
    vec3 Color;
} Vertex;

// Сцена

// Сколько обьектов на сцене
static int ObjectsCount = 2;

// #define OBJECTS_COUNT 1

// Надстройки объектов
static float Object[100][21] =
{
    {5., 1., 2., 3.,      1., 0., 0.,     0., 0., 0.,     0., 0., 0.,     1.,0.,0., 0., 0., 0.,    2.,     0.25},
    {5., 4., 5., 6.,      1., 0., 0.,     0., 0., 0.,     0., 0., 0.,     1.,0.,0., 0., 0., 0.,    2.,     0.25}
};

typedef struct
{
    vec3 PlayerPosXYZ;
    float CamRotationX;
    float CamRotationY;
    int WindowWidth;
    int WindowHeight;
    int EngineStatus;
    int Framerate;
    float MenuButtonsPos;
    int MenuWindowMode;
    int ObjectsCount;
    float ObjectMaps[100][21];
} UniformBufferObject;

#define MAX_FRAMES_IN_FLIGHT 2

// Слои валидации (отладка значений для правильной работы Vulkan)
#define NUM_VALIDATION_LAYERS 1
const char* ValidationLayers[NUM_VALIDATION_LAYERS] = { "VK_LAYER_KHRONOS_validation" };

#define NUM_DEVICE_EXTENSIONS 1
const char* DeviceExtensions[NUM_DEVICE_EXTENSIONS] = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

static SDL_Window* Window  = NULL; // Для окна
static SDL_Cursor* Cursor;

static VkInstance Instance = {}; /* Для информации экземпляра Vulkan (связи между программой и
                                    графической библиотекой) */
static VkDebugUtilsMessengerEXT DebugMessenger = {}; /* Для отладочного мессенджера (информация
                                                 сообщений слоев валидации для Vulkan) */
static VkSurfaceKHR Surface            = {}; /* Для вывода Vulkan в окне */
static VkPhysicalDevice PhysicalDevice = VK_NULL_HANDLE; /* Ссылка на выбранную видеокарту */
static VkDevice Device                 = {}; /* Для информации логических устройств
                                             (описания возможностей выбранной видеокарты) */

static VkQueue GraphicsQueue = {}; // Для информаций об очередях графических команд
static VkQueue PresentQueue  = {};

// Для Image view - Просмоторщика кадра
static VkSwapchainKHR SwapChain             = {};
static uint32_t SwapChainImagesCount        = 0;
static VkImage *SwapChainImages             = NULL;
static VkFormat SwapChainImageFormat        = VK_FORMAT_UNDEFINED;
static VkExtent2D SwapChainExtent           = {};
static uint32_t SwapChainImageViewCount     = 0;
static VkImageView *SwapChainImageViews     = NULL;
static uint32_t SwapChainFramebuffersCount  = 0;
static VkFramebuffer *SwapChainFramebuffers = NULL;

static VkRenderPass RenderPass                   = {};
static VkDescriptorSetLayout DescriptorSetLayout = {};
static VkPipelineLayout PipelineLayout           = {};
static VkPipeline GraphicsPipeline               = {};

static VkDescriptorPool DescriptorPool                      = {};
static VkDescriptorSet DescriptorSets[MAX_FRAMES_IN_FLIGHT] = {};

static VkCommandPool CommandPool                            = {};
static VkCommandBuffer CommandBuffers[MAX_FRAMES_IN_FLIGHT] = {};

#define TEXTURE_ELEMENTS 30
const char * TextureNames[] =
{
    "content/mahbase.ktx2",
    "content/grass.ktx2",
    "content/snow.ktx2",
    "content/sand.ktx2",
    "content/leaves.ktx2",
    "content/oak.ktx2",
    "content/birch.ktx2",
    "content/wood1.ktx2",
    "content/wood2.ktx2",
    "content/wood3.ktx2",
    "content/art1.ktx2",
    "content/art2.ktx2",
    "content/cube.ktx2",
    "content/plate.ktx2",
    "content/floor.ktx2",
    "content/sandstone.ktx2",
    "content/cobblestone.ktx2",
    "content/wool.ktx2",
    "content/junk.ktx2",
    "content/dangerous.ktx2",
    "content/bricks.ktx2",

    "content/x.ktx2",
    "content/y.ktx2",
    "content/z.ktx2",
    "content/rx.ktx2",
    "content/ry.ktx2",
    "content/rz.ktx2",
    "content/sizex.ktx2",
    "content/sizey.ktx2",
    "content/sizez.ktx2"

};

static VkImage TextureImage[TEXTURE_ELEMENTS]                = {};
static VkDeviceMemory TextureImageMemory[TEXTURE_ELEMENTS]   = {};
static VkImageView TextureImageViews[TEXTURE_ELEMENTS]       = {};
static VkSampler TextureSampler                              = {};

static VkSemaphore ImageAvailableSemaphores[MAX_FRAMES_IN_FLIGHT] = {};
static VkSemaphore RenderFinishedSemaphores[MAX_FRAMES_IN_FLIGHT] = {};
static VkFence InFlightFences[MAX_FRAMES_IN_FLIGHT]               = {};

static int CurrentFrame        = 0;
static bool FramebufferResized = false;

#define NUM_VERTICES 4

static Vertex Vertices[NUM_VERTICES] = {
    {{-1.0f, -1.0f}, {1.0f, 0.0f, 0.0f}},
    {{1.0f, -1.0f}, {0.0f, 1.0f, 0.0f}},
    {{1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}},
    {{-1.0f, 1.0f}, {1.0f, 1.0f, 1.0f}}
};

#define NUM_VERTEX_INDICES 6

static uint16_t VertexIndices[NUM_VERTEX_INDICES] = { 0, 1, 2, 2, 3, 0 };

static VkBuffer VertexBuffer             = {};
static VkDeviceMemory VertexBufferMemory = {};

static VkBuffer IndexBuffer              = {};
static VkDeviceMemory IndexBufferMemory  = {};

static VkBuffer UniformBuffers[MAX_FRAMES_IN_FLIGHT]             = {};
static VkDeviceMemory UniformBuffersMemory[MAX_FRAMES_IN_FLIGHT] = {};

void* UniformBuffersMapped[MAX_FRAMES_IN_FLIGHT] = {};

const int CommandBuffersCount           = MAX_FRAMES_IN_FLIGHT;
const int ImageAvailableSemaphoresCount = MAX_FRAMES_IN_FLIGHT;
const int RenderFinishedSemaphoresCount = MAX_FRAMES_IN_FLIGHT;
const int InFlightFencesCount           = MAX_FRAMES_IN_FLIGHT;

static float MenuButtonsPos = 1;
static float MenuWindowMode;

static bool ButtonXSelected, ButtonYSelected, ButtonZSelected,
            RotateXSelected, RotateYSelected, RotateZSelected;
/*
static int Terrain[128][128]; // 1-ое - это высота Y по оси X, а 2-ое - Высота по оси Z

#undef RAND_MAX
#define RAND_MAX 5

void GenerateTerrain(int Seed)
{
    srand(Seed);

    for (int a = 0; a <= 63; a++)
    {
        for (int b = 0; b <= 63; b++)
        {
            Terrain[b * 2][a * 2] = rand();
        }
    }

    for (int a = 0; a <= 63; a++)
    {
        for (int b = 0; b <= 63; b++)
        {
            Terrain[a * 2][b * 2] = rand();
        }
    }
}
*/

// Одна координата GLSL в экранную координату окна
int ConvertGlslCoord(float InputCoord, int ScreenSize)
{
     return ((InputCoord + 1) / 2.0) * ScreenSize;
}

float ConvertCoordToCenter(float InputCoord, float ScreenSize)
{
     return InputCoord - (ScreenSize / 2);
}

float ConvertScreenCoordX(float InputCoord, float ScreenSizeX, float ScreenSizeY)
{
     return (-ScreenSizeX + 2.0*InputCoord)/ScreenSizeY;
}

float ConvertScreenCoordY(float InputCoord, float ScreenSizeX, float ScreenSizeY)
{
     return ((-ScreenSizeY + 2.0*InputCoord)/ScreenSizeY) * -1;
}

bool IsPointInsideBox(vec3 Point, vec3 ObjectStart, vec3 ObjectEnd)
{   // определить коллизию
    return (
               Point[0] <= ObjectStart[0] &&
               Point[0] >= ObjectEnd[0] &&
               Point[1] <= ObjectStart[1] &&
               Point[1] >= ObjectEnd[1] &&
               Point[2] <= ObjectStart[2] &&
               Point[2] >= ObjectEnd[2]
           );
}

bool IsPointInsideRectangle2D(float PointX, float PointY, float SizeWidth, float SizeHeight,
        float OffsetX, float OffsetY)
{   // определить коллизию
    return (
               PointX > OffsetX &&
               PointY + 0.1 > OffsetY &&
               PointX < OffsetX + SizeWidth &&
               PointY + 0.1 < OffsetY + SizeHeight
            );
}

bool IsPointOnTriangle(float PointX, float PointY, float PointZ, float ax, float ay,
                       float az, float bx, float by, float bz,  float cx, float cy, float cz)
{
    double TotalAngles = 0.0f;

    vec3 v1;
    v1[0] = PointX - ax;
    v1[1] = PointY - ay;
    v1[2] = PointZ - az;

    vec3 v2;
    v2[0] = PointX - bx;
    v2[1] = PointY - by;
    v2[2] = PointZ - bz;

    vec3 v3;
    v3[0] = PointX - cx;
    v3[1] = PointY - cy;
    v3[2] = PointZ - cz;

    vec3_normalize(v1);
    vec3_normalize(v2);
    vec3_normalize(v3);

    TotalAngles += acos(dot(v1,v2));
    TotalAngles += acos(dot(v2,v3));
    TotalAngles += acos(dot(v3,v1));

    if (fabs(TotalAngles-2*M_PI) <= 0.005)
        return true;

    return false;
}

/*
float IsPointInSphere(vec3 pos, float rad)
{
  return length(pos) - rad;
}
*/

bool IsPointOnPlane(float PointX, float PointY, float PointZ, float ax, float ay,
                    float az, float bx, float by, float bz,  float cx, float cy, float cz,
                    float dx, float dy, float dz)
{
    double TotalAngles = 0.0f;

    vec3 v1;
    v1[0] = PointX - ax;
    v1[1] = PointY - ay;
    v1[2] = PointZ - az;

    vec3 v2;
    v2[0] = PointX - bx;
    v2[1] = PointY - by;
    v2[2] = PointZ - bz;

    vec3 v3;
    v3[0] = PointX - cx;
    v3[1] = PointY - cy;
    v3[2] = PointZ - cz;

    vec3 v4;
    v4[0] = PointX - dx;
    v4[1] = PointY - dy;
    v4[2] = PointZ - dz;

    vec3_normalize(v1);
    vec3_normalize(v2);
    vec3_normalize(v3);
    vec3_normalize(v4);

    TotalAngles += acos(dot(v1,v2));
    TotalAngles += acos(dot(v2,v3));
    TotalAngles += acos(dot(v3,v4));
    TotalAngles += acos(dot(v4,v1));

    if (fabs(TotalAngles-2*M_PI) <= 0.005)
        return true;

    return false;
}

bool IntersectAABB(vec3 FirstObjectPos, vec3 FirstObjectEnds, vec3 SecondObjectPos,
               vec3 SecondObjectEnds) { // определить коллизию
    return (
               FirstObjectPos[0] <= SecondObjectPos[0] &&
               FirstObjectEnds[0] >= SecondObjectEnds[0] &&
               FirstObjectPos[1] <= SecondObjectPos[1] &&
               FirstObjectEnds[1] >= SecondObjectEnds[1] &&
               FirstObjectPos[2] <= SecondObjectPos[2] &&
               FirstObjectEnds[2] >= SecondObjectEnds[2]
           );
}

void ClickOnObject()
{
    SDL_GetMouseState(&CurFirstPosX, &CurFirstPosY);
    vec3 ClickDotPos       = { PlayerPosX, PlayerPosY, PlayerPosZ };

    CurChangedPosX = ConvertScreenCoordX(CurFirstPosX, SDL_Width, SDL_Height);
    CurChangedPosY = ConvertScreenCoordY(CurFirstPosY, SDL_Width, SDL_Height);

    vec3 ClickDotDirection = { CamRotationX - CurChangedPosX, CamRotationY -
        CurChangedPosY, 0.0 };

    for (int i = 0; i <= 1000; i++)
    {
        if (IsPointOnPlane(ClickDotPos[0], ClickDotPos[1], ClickDotPos[2], 1, 1, 1, 1, 10, 50, 50,
            10, 50, 50, 1, 1))
        {
            PlayerPosX = ClickDotPos[0];
            PlayerPosY = ClickDotPos[1];
            PlayerPosZ = ClickDotPos[2];

            SDL_Log("OBALDET FACE SELECTED!!!!\n");
            return;
        }

        ClickDotPos[0] += cos(ClickDotDirection[0] - 55);
        ClickDotPos[1] += ClickDotDirection[1];
        ClickDotPos[2] -= sin(ClickDotDirection[0] - 55);
    }

}

// Проверка на доступность слоев валидации
bool CheckValidationLayerSupport()
{
    uint32_t LayerCount;
    vkEnumerateInstanceLayerProperties(&LayerCount, NULL);

    VkLayerProperties* AvailableLayers = malloc(sizeof(VkLayerProperties) * LayerCount);
    vkEnumerateInstanceLayerProperties(&LayerCount, AvailableLayers);

    for (int i = 0; i < NUM_VALIDATION_LAYERS; i++)
    {
        bool LayerFound = false;

        for (uint32_t j = 0; j < LayerCount; j++)
        {
            if (strcmp(ValidationLayers[i], AvailableLayers[j].layerName) == 0)
            {
                LayerFound = true;
                break;
            }
        }

        if (!LayerFound) return false;
    }

    return true;
}

char const * const * GetRequiredExtensions(uint32_t* Count)
{
    assert(Count != NULL);

    // Получаем расширения для работы Vulkan с окнами SDL
    char const * const * SDL_Extensions = SDL_Vulkan_GetInstanceExtensions(Count);

    if (SDL_Extensions == NULL)
    {
        fprintf(stderr, "Failed to get required extensions from GLFW\n");
        exit(1);
    }

    if (!EnableValidationLayers) return SDL_Extensions;

    const char** Extensions = malloc(sizeof(const char*) * (*Count + 1));
    memcpy(Extensions, SDL_Extensions, sizeof(const char*) * *Count);
    Extensions[*Count] = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
    *Count += 1;

    return (char const * const *) Extensions;
}

// Здесь происходит предупреждение от компилятора, что некоторые входные переменные не учавствуют
// в функции, но так и надо, потому что почему то вулкан отправляет все и вся для отладки.
static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(           /* Функция для сообщений слоев
                                                                валидации */
    VkDebugUtilsMessageSeverityFlagBitsEXT MessageSeverity,    // Серьезность сообщения
    VkDebugUtilsMessageTypeFlagsEXT MessageType,               // Причина такого сообщения
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, // Детали сообщения
    void* pUserData)                                           // указатель переданный сюда
{
    const char * MessageMark; // Для записи серьезности сообщения на русском

    // Время появления сообщения
    time_t mytime = time(NULL);
    struct tm *now = localtime(&mytime);

    // Обработка серьезности сообщения
    //if (messageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT)
    //{
    //  MessageMark = "Работаю над... ";
    //}

    if (MessageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT)
        MessageMark = "INFO!";
    if (MessageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
        MessageMark = "WARNING!!";
    if (MessageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
        MessageMark = "ERROR!!!";

    // Вывод сообщения с показыванием ее времени и серьезности
    printf("[%d:%d:%d] Validation layer: %s %s\n", now->tm_hour, now->tm_min, now->tm_sec,
           MessageMark, pCallbackData->pMessage);

    return VK_FALSE;
}


void PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT* CreateInfo)
{
    *CreateInfo = (VkDebugUtilsMessengerCreateInfoEXT) {};
    CreateInfo->sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    CreateInfo->messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
                                  VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                                  VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    CreateInfo->messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                              VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                              VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
    CreateInfo->pfnUserCallback = DebugCallback;
}

QueueFamilyIndices FindQueueFamilies(VkPhysicalDevice Device)
{
    QueueFamilyIndices Indices = {};

    uint32_t QueueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(Device, &QueueFamilyCount, NULL);

    VkQueueFamilyProperties* QueueFamilies = malloc(sizeof(
                VkQueueFamilyProperties) * QueueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(Device, &QueueFamilyCount, QueueFamilies);

    for (uint32_t i = 0; i < QueueFamilyCount; i++)
    {
        if (QueueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
        {
            Indices.GraphicsFamily = i;
            Indices.HasGraphicsFamily = true;
        }

        VkBool32 PresentSupport = false;
        vkGetPhysicalDeviceSurfaceSupportKHR(Device, i, Surface, &PresentSupport);

        if (PresentSupport)
        {
            Indices.PresentFamily = i;
            Indices.HasPresentFamily = true;
        }

        if (Indices.HasGraphicsFamily && Indices.HasPresentFamily) break;
    }

    free(QueueFamilies);

    return Indices;
}

SwapChainSupportDetails QuerySwapChainSupport(VkPhysicalDevice Device)
{
    SwapChainSupportDetails Details = {};

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(Device, Surface, &Details.Capabilities);

    vkGetPhysicalDeviceSurfaceFormatsKHR(Device, Surface, &Details.FormatsCount, NULL);
    Details.Formats = malloc(sizeof(VkSurfaceFormatKHR) * Details.FormatsCount);
    vkGetPhysicalDeviceSurfaceFormatsKHR(Device, Surface, &Details.FormatsCount, Details.Formats);

    vkGetPhysicalDeviceSurfacePresentModesKHR(Device, Surface, &Details.PresentModesCount, NULL);
    Details.PresentModes = malloc(sizeof(VkPresentModeKHR) * Details.PresentModesCount);
    vkGetPhysicalDeviceSurfacePresentModesKHR(Device, Surface, &Details.PresentModesCount,
            Details.PresentModes);

    return Details;
}

void FreeSwapChainSupport(SwapChainSupportDetails* Details)
{
    free(Details->Formats);
    free(Details->PresentModes);
}

VkPhysicalDevice PickPhysicalDevice(void)
{
    uint32_t DeviceCount = 0;
    vkEnumeratePhysicalDevices(Instance, &DeviceCount, NULL);

    if (DeviceCount == 0)
    {
        fprintf(stderr, "failed to find GPUs with Vulkan support!\n");
        exit(1);
    }

    VkPhysicalDevice* Devices = malloc(sizeof(VkPhysicalDevice) * DeviceCount);
    vkEnumeratePhysicalDevices(Instance, &DeviceCount, Devices);

    VkPhysicalDevice PhysicalDevice = VK_NULL_HANDLE;

    for (uint32_t i = 0; i < DeviceCount; i++)
    {
        printf(" Physical Device %d\n", i);
        QueueFamilyIndices Indices = FindQueueFamilies(Devices[i]);

        printf("  Graphics Family: %d\n", Indices.GraphicsFamily);
        printf("  Present Family: %d\n", Indices.PresentFamily);

        uint32_t ExtensionCount;
        vkEnumerateDeviceExtensionProperties(Devices[i], NULL, &ExtensionCount, NULL);

        VkExtensionProperties* available_extensions = malloc(sizeof(VkExtensionProperties)
                * ExtensionCount);
        vkEnumerateDeviceExtensionProperties(Devices[i], NULL, &ExtensionCount,
                                             available_extensions);

        // Для проверки поддерживаются ли нужные расширения
        bool RequiredExtensionsSupported = true;

        for (int j = 0; j < NUM_DEVICE_EXTENSIONS; j++)
        {
            bool ExtensionFound = false;

            for (uint32_t k = 0; k < ExtensionCount; k++)
            {
                if (strcmp(DeviceExtensions[j], available_extensions[k].extensionName) == 0)
                {
                    ExtensionFound = true;
                    break;
                }
            }

            if (!ExtensionFound)
            {
                RequiredExtensionsSupported = false;
                printf("Extension %s not supported\n", DeviceExtensions[j]);
                break;
            }
        }

        free(available_extensions);

        if (!RequiredExtensionsSupported) continue;

        SwapChainSupportDetails SwapChainSupport = QuerySwapChainSupport(Devices[i]);
        bool SwapChainAdequate = SwapChainSupport.FormatsCount > 0
                                 && SwapChainSupport.PresentModesCount > 0;
        FreeSwapChainSupport(&SwapChainSupport);

        if (Indices.HasGraphicsFamily && Indices.HasPresentFamily && SwapChainAdequate)
        {
            printf(" Device %d is suitable\n", i);
            PhysicalDevice = Devices[i];
            break;
        }
    }

    free(Devices);
    return PhysicalDevice;
}

VkExtent2D ChooseSwapExtent(VkSurfaceCapabilitiesKHR *Capabilities)
{
    if (Capabilities->currentExtent.width != 0xFFFFFFFF)
    {
        return Capabilities->currentExtent;
    }
    else
    {
        SDL_GetWindowSize(Window, &SDL_Width, &SDL_Height);

        VkExtent2D ActualExtent = { SDL_Width, SDL_Height };

        // Ограничиваем ширину и высоту минимальными/максимальными значениями
        if (ActualExtent.width <= Capabilities->minImageExtent.width)
        {
            ActualExtent.width = Capabilities->minImageExtent.width;
        }
        else
            if (ActualExtent.width >= Capabilities->maxImageExtent.width)
        {
            ActualExtent.width = Capabilities->maxImageExtent.width;
        }

        if (ActualExtent.height <= Capabilities->minImageExtent.height)
        {
            ActualExtent.height = Capabilities->minImageExtent.height;
        }
        else
            if (ActualExtent.height >= Capabilities->maxImageExtent.height)
        {
            ActualExtent.height = Capabilities->maxImageExtent.height;
        }

        return ActualExtent;
    }
}

void CreateImageViews(void)
{
    SwapChainImageViewCount = SwapChainImagesCount;
    SwapChainImageViews = malloc(sizeof(VkImageView) * SwapChainImageViewCount);

    for (size_t i = 0; i < SwapChainImageViewCount; i++)
    {
        VkImageViewCreateInfo CreateInfo = {};
        CreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        CreateInfo.image = SwapChainImages[i];
        CreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        CreateInfo.format = SwapChainImageFormat;
        CreateInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        CreateInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        CreateInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        CreateInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        CreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        CreateInfo.subresourceRange.baseMipLevel = 0;
        CreateInfo.subresourceRange.levelCount = 1;
        CreateInfo.subresourceRange.baseArrayLayer = 0;
        CreateInfo.subresourceRange.layerCount = 1;

        if (vkCreateImageView(Device, &CreateInfo, NULL, &SwapChainImageViews[i])
                != VK_SUCCESS)
        {
            fprintf(stderr, "failed to create image views!");
            exit(1);
        }
    }

    printf(" Image views created\n");
}

void CleanupImageViews(void)
{
    for (size_t i = 0; i < SwapChainImageViewCount; i++)
    {
        vkDestroyImageView(Device, SwapChainImageViews[i], NULL);
    }

    free(SwapChainImageViews);
    SwapChainImageViews = NULL;
    SwapChainImageViewCount = 0;
}

void CreateFramebuffers()
{
    SwapChainFramebuffersCount = SwapChainImageViewCount;
    SwapChainFramebuffers = malloc(sizeof(VkFramebuffer) * SwapChainFramebuffersCount);

    for (size_t i = 0; i < SwapChainImageViewCount; i++)
    {
        VkImageView attachments[] = { SwapChainImageViews[i] };

        VkFramebufferCreateInfo FramebufferInfo = {};
        FramebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        FramebufferInfo.renderPass = RenderPass;
        FramebufferInfo.attachmentCount = 1;
        FramebufferInfo.pAttachments = attachments;
        FramebufferInfo.width = SwapChainExtent.width;
        FramebufferInfo.height = SwapChainExtent.height;
        FramebufferInfo.layers = 1;

        if (vkCreateFramebuffer(Device, &FramebufferInfo, NULL, &SwapChainFramebuffers[i])
                != VK_SUCCESS)
        {
            fprintf(stderr, "failed to create framebuffer!");
            exit(1);
        }
    }

    printf(" Created %d framebuffers\n", SwapChainFramebuffersCount);
}

void CleanupFramebuffers()
{
    for (size_t i = 0; i < SwapChainFramebuffersCount; i++)
    {
        vkDestroyFramebuffer(Device, SwapChainFramebuffers[i], NULL);
    }

    free(SwapChainFramebuffers);
    SwapChainFramebuffers = NULL;
    SwapChainFramebuffersCount = 0;
}

uint32_t FindMemoryType(uint32_t TypeFilter, VkMemoryPropertyFlags Properties)
{
    // См. https://vulkan-tutorial.com/Vertex_buffers/Staging_buffer#page_Memory_types

    VkPhysicalDeviceMemoryProperties MemProperties;
    vkGetPhysicalDeviceMemoryProperties(PhysicalDevice, &MemProperties);

    for (uint32_t i = 0; i < MemProperties.memoryTypeCount; i++)
    {
        if ((TypeFilter & (1 << i)) && (MemProperties.memoryTypes[i].propertyFlags & Properties)
                == Properties) return i;
    }

    fprintf(stderr, "failed to find suitable memory type!");
    exit(1);
}

void CreateBuffer(VkDeviceSize Size, VkBufferUsageFlags Usage, VkMemoryPropertyFlags Properties,
                  VkBuffer *Buffer, VkDeviceMemory *BufferMemory)
{
    VkBufferCreateInfo BufferInfo = {};
    BufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    BufferInfo.size = Size;
    BufferInfo.usage = Usage;
    BufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(Device, &BufferInfo, NULL, Buffer) != VK_SUCCESS)
    {
        fprintf(stderr, "Failed to create buffer");
        exit(1);
    }

    VkMemoryRequirements MemRequirements = {};
    vkGetBufferMemoryRequirements(Device, *Buffer, &MemRequirements);

    VkMemoryAllocateInfo AllocInfo = {};
    AllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    AllocInfo.allocationSize = MemRequirements.size;
    AllocInfo.memoryTypeIndex = FindMemoryType(MemRequirements.memoryTypeBits, Properties);

    if (vkAllocateMemory(Device, &AllocInfo, NULL, BufferMemory) != VK_SUCCESS)
    {
        fprintf(stderr, "Failed to allocate buffer memory");
        exit(1);
    }

    vkBindBufferMemory(Device, *Buffer, *BufferMemory, 0);
}

VkCommandBuffer BeginSingleTimeCommands()
{
    VkCommandBufferAllocateInfo AllocInfo = {};
    AllocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    AllocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    AllocInfo.commandPool = CommandPool;
    AllocInfo.commandBufferCount = 1;

    VkCommandBuffer CommandBuffer;
    vkAllocateCommandBuffers(Device, &AllocInfo, &CommandBuffer);

    VkCommandBufferBeginInfo BeginInfo = {};
    BeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    BeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vkBeginCommandBuffer(CommandBuffer, &BeginInfo);

    return CommandBuffer;
}

void EndSingleTimeCommands(VkCommandBuffer CommandBuffer)
{
    vkEndCommandBuffer(CommandBuffer);

    VkSubmitInfo SubmitInfo = {};
    SubmitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    SubmitInfo.commandBufferCount = 1;
    SubmitInfo.pCommandBuffers = &CommandBuffer;

    vkQueueSubmit(GraphicsQueue, 1, &SubmitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(GraphicsQueue);

    vkFreeCommandBuffers(Device, CommandPool, 1, &CommandBuffer);
}


void CopyBuffer(VkBuffer SrcBuffer, VkBuffer DstBuffer, VkDeviceSize Size)
{
    VkCommandBuffer CommandBuffer = BeginSingleTimeCommands();

    VkBufferCopy CopyRegion = {};
    CopyRegion.size = Size;
    vkCmdCopyBuffer(CommandBuffer, SrcBuffer, DstBuffer, 1, &CopyRegion);

    EndSingleTimeCommands(CommandBuffer);
}


void CopyBufferToImage(VkBuffer Buffer, VkImage Image, uint32_t Width, uint32_t Height)
{
    VkCommandBuffer CommandBuffer = BeginSingleTimeCommands();

    VkBufferImageCopy Region = {};
    Region.bufferOffset = 0;
    Region.bufferRowLength = 0;
    Region.bufferImageHeight = 0;
    Region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    Region.imageSubresource.mipLevel = 0;
    Region.imageSubresource.baseArrayLayer = 0;
    Region.imageSubresource.layerCount = 1;
    Region.imageOffset.x = 0;
    Region.imageOffset.y = 0;
    Region.imageOffset.z = 0;
    Region.imageExtent.width = Width;
    Region.imageExtent.height = Height;
    Region.imageExtent.depth = 1;

    vkCmdCopyBufferToImage(CommandBuffer, Buffer, Image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1,
            &Region);

    EndSingleTimeCommands(CommandBuffer);
}

void TransitionImageLayout(VkImage Image, VkImageLayout OldLayout, VkImageLayout NewLayout)
{
    VkCommandBuffer CommandBuffer = BeginSingleTimeCommands();

    VkImageMemoryBarrier Barrier = {};
    Barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    Barrier.oldLayout = OldLayout;
    Barrier.newLayout = NewLayout;
    Barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    Barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    Barrier.image = Image;
    Barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    Barrier.subresourceRange.baseMipLevel = 0;
    Barrier.subresourceRange.levelCount = 1;
    Barrier.subresourceRange.baseArrayLayer = 0;
    Barrier.subresourceRange.layerCount = 1;

    VkPipelineStageFlags SourceStage;
    VkPipelineStageFlags DestinationStage;

    if (OldLayout == VK_IMAGE_LAYOUT_UNDEFINED && NewLayout ==
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
    {
        Barrier.srcAccessMask = 0;
        Barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

        SourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
        DestinationStage = VK_PIPELINE_STAGE_TRANSFER_BIT;

        vkCmdPipelineBarrier(CommandBuffer, SourceStage, DestinationStage, 0, 0, NULL, 0, NULL, 1,
            &Barrier);
    }
    else
        if (OldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && NewLayout ==
                VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
    {
        Barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        Barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

        SourceStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        DestinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;

        vkCmdPipelineBarrier(CommandBuffer, SourceStage, DestinationStage, 0, 0, NULL, 0, NULL, 1,
            &Barrier);
    }
    else
    {
        puts("Invalid argument: unsupported layout transition!");
    }

    EndSingleTimeCommands(CommandBuffer);
}

void CreateImage(uint32_t Width, uint32_t Height, VkFormat Format, VkImageTiling Tiling,
    VkImageUsageFlags Usage, VkMemoryPropertyFlags Properties, VkImage *Image,
        VkDeviceMemory *ImageMemory)
{
    VkImageCreateInfo ImageInfo = {};
    ImageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    ImageInfo.imageType = VK_IMAGE_TYPE_2D;
    ImageInfo.extent.width = Width;
    ImageInfo.extent.height = Height;
    ImageInfo.extent.depth = 1;
    ImageInfo.mipLevels = 1;
    ImageInfo.arrayLayers = 1;
    ImageInfo.format = Format;
    ImageInfo.tiling = Tiling;
    ImageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    ImageInfo.usage = Usage;
    ImageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    ImageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateImage(Device, &ImageInfo, NULL, Image) != VK_SUCCESS)
    {
        fprintf(stderr, "Failed to create image!");
        exit(1);
    }

    VkMemoryRequirements MemRequirements = {};
    vkGetImageMemoryRequirements(Device, *Image, &MemRequirements);

    VkMemoryAllocateInfo AllocInfo = {};
    AllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    AllocInfo.allocationSize = MemRequirements.size;
    AllocInfo.memoryTypeIndex = FindMemoryType(MemRequirements.memoryTypeBits, Properties);

    if (vkAllocateMemory(Device, &AllocInfo, NULL, ImageMemory) != VK_SUCCESS)
    {
        fprintf(stderr, "Failed to allocate image memory!");
        exit(1);
    }

    vkBindImageMemory(Device, *Image, *ImageMemory, 0);
}

void CreateTextureImage()
{
    for (int i = 0; i < TEXTURE_ELEMENTS; i++)
    {
        // Загрузка текстуры в формате KTX2
        ktxTexture* KTXTexture;
        KTX_error_code Result = ktxTexture_CreateFromNamedFile(TextureNames[i],
                KTX_TEXTURE_CREATE_LOAD_IMAGE_DATA_BIT, &KTXTexture);

        if (Result != KTX_SUCCESS)
        {
            fprintf(stderr, "failed to load KTX texture image!");
        }

        // Получаем информацию о текстуре
        uint32_t TextureWidth = KTXTexture->baseWidth;
        uint32_t TextureHeight = KTXTexture->baseHeight;
        ktx_size_t ImageSize = ktxTexture_GetImageSize(KTXTexture, 0);
        ktx_uint8_t* KTXTextureData = ktxTexture_GetData(KTXTexture);

        // Создаем промежуточный буфер для текстуры
        VkBuffer StagingBuffer;
        VkDeviceMemory StagingBufferMemory;
        CreateBuffer(
            ImageSize,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &StagingBuffer,
            &StagingBufferMemory);

        // Копируем данные о текстуре в созданный буфер
        void *Data;
        vkMapMemory(Device, StagingBufferMemory, 0, ImageSize, 0, &Data);
        memcpy(Data, KTXTextureData, (size_t) ImageSize);
        vkUnmapMemory(Device, StagingBufferMemory);

        // Почистить уже ненужные ресурсы от текстуры
        ktxTexture_Destroy(KTXTexture);

        // Создаем текстурное изображение
        CreateImage(TextureWidth, TextureHeight, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_TILING_OPTIMAL,
                 VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                    VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, &TextureImage[i],
                        &TextureImageMemory[i]);

        // Копируем данные из промежуточного буфера в текстурное изображение
        TransitionImageLayout(TextureImage[i], VK_IMAGE_LAYOUT_UNDEFINED,
                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

        CopyBufferToImage(StagingBuffer, TextureImage[i], TextureWidth, TextureHeight);

        TransitionImageLayout(TextureImage[i], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

        vkDestroyBuffer(Device, StagingBuffer, NULL);
        vkFreeMemory(Device, StagingBufferMemory, NULL);
    }
}

void CreateTextureImageViews()
{
    for (int i = 0; i < TEXTURE_ELEMENTS; i++)
    {
        VkImageViewCreateInfo CreateInfo = {};

        CreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        CreateInfo.image = TextureImage[i];
        CreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        CreateInfo.format = VK_FORMAT_R8G8B8A8_SRGB;
        CreateInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        CreateInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        CreateInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        CreateInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        CreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        CreateInfo.subresourceRange.baseMipLevel = 0;
        CreateInfo.subresourceRange.levelCount = 1;
        CreateInfo.subresourceRange.baseArrayLayer = 0;
        CreateInfo.subresourceRange.layerCount = 1;

        if (vkCreateImageView(Device, &CreateInfo, NULL, &TextureImageViews[i])
                != VK_SUCCESS)
        {
            fprintf(stderr, "failed to create texture image views!");
            exit(1);
        }
    }
}

void CreateTextureSampler()
{
    VkPhysicalDeviceProperties Properties = {};
    vkGetPhysicalDeviceProperties(PhysicalDevice, &Properties);

    VkSamplerCreateInfo SamplerInfo = {};
    SamplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    SamplerInfo.magFilter = VK_FILTER_LINEAR;
    SamplerInfo.minFilter = VK_FILTER_LINEAR;
    SamplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    SamplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    SamplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    SamplerInfo.anisotropyEnable = VK_TRUE;
    SamplerInfo.maxAnisotropy = Properties.limits.maxSamplerAnisotropy;
    SamplerInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
    SamplerInfo.unnormalizedCoordinates = VK_FALSE;
    SamplerInfo.compareEnable = VK_FALSE;
    SamplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;
    SamplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;

    if (vkCreateSampler(Device, &SamplerInfo, NULL, &TextureSampler) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create texture sampler!");
        exit(1);
    }
}

void CreateSwapChain()
{
    SwapChainSupportDetails SwapChainSupport = QuerySwapChainSupport(PhysicalDevice);

    if (SwapChainSupport.FormatsCount == 0)
    {
        fprintf(stderr, "Swap chain support not available (no formats)\n");
        exit(1);
    }
    else
        if (SwapChainSupport.PresentModesCount == 0)
    {
        fprintf(stderr, "Swap chain support not available (no present modes)\n");
        exit(1);
    }

    printf(" Swap chain support: %d formats, %d present modes\n", SwapChainSupport.FormatsCount,
           SwapChainSupport.PresentModesCount);

    // Выбрать наилучший формат видеокарты из доступных

    VkSurfaceFormatKHR SurfaceFormat = SwapChainSupport.Formats[0];

    for (uint32_t i = 0; i < SwapChainSupport.FormatsCount; i++)
    {
        if (SwapChainSupport.Formats[i].format == VK_FORMAT_B8G8R8A8_SRGB &&
                SwapChainSupport.Formats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
        {
            SurfaceFormat = SwapChainSupport.Formats[i];
            break;
        }
    }

    // Выбираем наилучший режим презентаций из доступных
    // VkPresentModeKHR PresentMode = chooseSwapPresentMode(SwapChainSupport.presentModes);
    VkPresentModeKHR PresentMode = VK_PRESENT_MODE_FIFO_KHR;

    for (uint32_t i = 0; i < SwapChainSupport.PresentModesCount; i++)
    {
        if (SwapChainSupport.PresentModes[i] == VK_PRESENT_MODE_MAILBOX_KHR)
        {
            PresentMode = SwapChainSupport.PresentModes[i];
            break;
        }
    }

    SwapChainExtent = ChooseSwapExtent(&SwapChainSupport.Capabilities);
    printf(" Swap chain extent: %d x %d\n", SwapChainExtent.width, SwapChainExtent.height);

    uint32_t ImageCount = SwapChainSupport.Capabilities.minImageCount + 1;
    if (SwapChainSupport.Capabilities.maxImageCount > 0 && ImageCount >
            SwapChainSupport.Capabilities.maxImageCount)
    {
        ImageCount = SwapChainSupport.Capabilities.maxImageCount;
    }

    VkSwapchainCreateInfoKHR CreateInfo = {};
    CreateInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    CreateInfo.surface = Surface;

    CreateInfo.minImageCount = ImageCount;
    CreateInfo.imageFormat = SurfaceFormat.format;
    CreateInfo.imageColorSpace = SurfaceFormat.colorSpace;
    CreateInfo.imageExtent = SwapChainExtent;
    CreateInfo.imageArrayLayers = 1;
    CreateInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

    QueueFamilyIndices Indices = FindQueueFamilies(PhysicalDevice);
    uint32_t QueueFamilyIndices[] = {Indices.GraphicsFamily, Indices.PresentFamily};

    if (Indices.GraphicsFamily != Indices.PresentFamily)
    {
        CreateInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        CreateInfo.queueFamilyIndexCount = 2;
        CreateInfo.pQueueFamilyIndices = QueueFamilyIndices;
    }
    else
    {
        CreateInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }

    CreateInfo.preTransform = SwapChainSupport.Capabilities.currentTransform;
    CreateInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    CreateInfo.presentMode = PresentMode;
    CreateInfo.clipped = VK_TRUE;

    if (vkCreateSwapchainKHR(Device, &CreateInfo, NULL, &SwapChain) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create swap chain!");
        exit(1);
    }

    vkGetSwapchainImagesKHR(Device, SwapChain, &SwapChainImagesCount, NULL);
    SwapChainImages = malloc(sizeof(VkImage) * SwapChainImagesCount);
    vkGetSwapchainImagesKHR(Device, SwapChain, &SwapChainImagesCount, SwapChainImages);

    SwapChainImageFormat = SurfaceFormat.format;

    FreeSwapChainSupport(&SwapChainSupport);

    printf("Swap chain created\n");
}

void CleanupSwapChain(void)
{
    printf("Cleaning up swap chain\n");
    CleanupFramebuffers();
    CleanupImageViews();
    vkDestroySwapchainKHR(Device, SwapChain, NULL);
}

void RecreateSwapChain()
{
    SDL_GetWindowSize(Window, &SDL_Width, &SDL_Height);

    vkDeviceWaitIdle(Device);

    CleanupSwapChain();

    CreateSwapChain();
    CreateImageViews();
    CreateFramebuffers();
}

VkShaderModule CreateShaderModule(const char* Code, size_t CodeSize)
{
    VkShaderModuleCreateInfo CreateInfo = {};
    CreateInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    CreateInfo.codeSize = CodeSize;
    CreateInfo.pCode = (const uint32_t*)Code;

    VkShaderModule ShaderModule;

    if (vkCreateShaderModule(Device, &CreateInfo, NULL, &ShaderModule) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create shader module!");
        exit(1);
    }

    return ShaderModule;
}

VkVertexInputBindingDescription GetBindingDescription()
{
    VkVertexInputBindingDescription BindingDescription = {};
    BindingDescription.binding = 0; // FIXME стояло 1 но с единицей много ошибок
    BindingDescription.stride = sizeof(Vertex);
    BindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

    return BindingDescription;
}

VkVertexInputAttributeDescription* GetAttributeDescriptions(size_t* count)
{
    VkVertexInputAttributeDescription* AttributeDescriptions
        = malloc(sizeof(VkVertexInputAttributeDescription) * 2);

    AttributeDescriptions[0] = (VkVertexInputAttributeDescription) {};
    AttributeDescriptions[0].binding = 1;
    AttributeDescriptions[0].location = 0;
    AttributeDescriptions[0].format = VK_FORMAT_R32G32_SFLOAT;
    AttributeDescriptions[0].offset = offsetof(Vertex, Pos);

    AttributeDescriptions[1] = (VkVertexInputAttributeDescription) {};
    AttributeDescriptions[1].binding = 1;
    AttributeDescriptions[1].location = 1;
    AttributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
    AttributeDescriptions[1].offset = offsetof(Vertex, Color);

    *count = 2;
    return AttributeDescriptions;
}

// Создание графического конвейера
void CreateGraphicsPipeline(void)
{
    size_t VertShaderCodeSize;
    char* VertShaderCode = ReadBinaryFile("content/shaders/Screen.spv", &VertShaderCodeSize);
    printf("Read %%lld bytes\n", VertShaderCodeSize);

    VkShaderModule VertShaderModule = CreateShaderModule(VertShaderCode,
                                      VertShaderCodeSize);
    free(VertShaderCode);

    size_t FragShaderCodeSize;
    char* FragShaderCode = ReadBinaryFile("content/shaders/Game.spv", &FragShaderCodeSize);
    printf(" Read %lldd bytes\n", FragShaderCodeSize);

    // Сделаем шейдерные модули локальными переменными потому что нам они нам не нужны всегда
    // Шейдерные модули - обертка для шейдерного байт-кода
    VkShaderModule FragShaderModule = CreateShaderModule(FragShaderCode, FragShaderCodeSize);
    free(FragShaderCode);

    // Связываем шейдеры и граф конвейер

    // Заполним структуру для вершинного шейдера
    VkPipelineShaderStageCreateInfo VertShaderStageInfo = {};
    VertShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    VertShaderStageInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;

    // Сообщим Vulkan'у на какой стадии конвейера будет работать шейдер
    VertShaderStageInfo.module = VertShaderModule;
    VertShaderStageInfo.pName = "main"; // Вызов точки входа

    VkPipelineShaderStageCreateInfo FragShaderStageInfo = {};
    FragShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    FragShaderStageInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    FragShaderStageInfo.module = FragShaderModule;
    FragShaderStageInfo.pName = "main";

    // Создадим массив со структурами (информацией) шейдеров)
    VkPipelineShaderStageCreateInfo ShaderStages[] = { VertShaderStageInfo, FragShaderStageInfo };

    // Получить формат описания вершинного шейдера
    VkVertexInputBindingDescription BindingDescription = GetBindingDescription();
    size_t AttributeDescriptionsCount;
    VkVertexInputAttributeDescription* AttributeDescriptions = GetAttributeDescriptions(
                &AttributeDescriptionsCount);

    VkPipelineVertexInputStateCreateInfo VertexInputInfo = {};
    VertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    VertexInputInfo.vertexBindingDescriptionCount = 1;
    VertexInputInfo.vertexAttributeDescriptionCount = AttributeDescriptionsCount;
    VertexInputInfo.pVertexBindingDescriptions = &BindingDescription;
    VertexInputInfo.pVertexAttributeDescriptions = AttributeDescriptions;

    VkPipelineInputAssemblyStateCreateInfo InputAssembly = {};
    InputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    InputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    InputAssembly.primitiveRestartEnable = VK_FALSE;

    VkPipelineViewportStateCreateInfo ViewportState = {};
    ViewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    ViewportState.viewportCount = 1;
    ViewportState.scissorCount = 1;

    VkPipelineRasterizationStateCreateInfo Rasterizer = {};
    Rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    Rasterizer.depthClampEnable = VK_FALSE;
    Rasterizer.rasterizerDiscardEnable = VK_FALSE;
    Rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
    Rasterizer.lineWidth = 1.0f;
    Rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
    Rasterizer.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    Rasterizer.depthBiasEnable = VK_FALSE;

    VkPipelineMultisampleStateCreateInfo Multisampling = {};
    Multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    Multisampling.sampleShadingEnable = VK_FALSE;
    Multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineColorBlendAttachmentState ColorBlendAttachment = {};
    ColorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT
                                          | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    ColorBlendAttachment.blendEnable = VK_FALSE;

    VkPipelineColorBlendStateCreateInfo ColorBlending = {};
    ColorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    ColorBlending.logicOpEnable = VK_FALSE;
    ColorBlending.logicOp = VK_LOGIC_OP_COPY;
    ColorBlending.attachmentCount = 1;
    ColorBlending.pAttachments = &ColorBlendAttachment;
    ColorBlending.blendConstants[0] = 0.0f;
    ColorBlending.blendConstants[1] = 0.0f;
    ColorBlending.blendConstants[2] = 0.0f;
    ColorBlending.blendConstants[3] = 0.0f;

    VkDynamicState DynamicStates[] = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };

    VkPipelineDynamicStateCreateInfo DynamicState = {};
    DynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    DynamicState.dynamicStateCount = 2;
    DynamicState.pDynamicStates = DynamicStates;

    VkPipelineLayoutCreateInfo PipelineLayoutInfo = {};
    PipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    PipelineLayoutInfo.setLayoutCount = 1;
    PipelineLayoutInfo.pSetLayouts = &DescriptorSetLayout;
    PipelineLayoutInfo.pushConstantRangeCount = 0;

    if (vkCreatePipelineLayout(Device, &PipelineLayoutInfo, NULL, &PipelineLayout)
            != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create pipeline layout!");
        exit(1);
    }

    VkGraphicsPipelineCreateInfo PipelineInfo = {};
    PipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    PipelineInfo.stageCount = 2;
    PipelineInfo.pStages = ShaderStages;
    PipelineInfo.pVertexInputState = &VertexInputInfo;
    PipelineInfo.pInputAssemblyState = &InputAssembly;
    PipelineInfo.pViewportState = &ViewportState;
    PipelineInfo.pRasterizationState = &Rasterizer;
    PipelineInfo.pMultisampleState = &Multisampling;
    PipelineInfo.pColorBlendState = &ColorBlending;
    PipelineInfo.pDynamicState = &DynamicState;
    PipelineInfo.layout = PipelineLayout;
    PipelineInfo.renderPass = RenderPass;
    PipelineInfo.subpass = 0;
    PipelineInfo.basePipelineHandle = VK_NULL_HANDLE;

    if (vkCreateGraphicsPipelines(Device, VK_NULL_HANDLE, 1, &PipelineInfo, NULL,
                                  &GraphicsPipeline) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create graphics pipeline!");
        exit(1);
    }

    vkDestroyShaderModule(Device, FragShaderModule, NULL);
    vkDestroyShaderModule(Device, VertShaderModule, NULL);


    free(AttributeDescriptions);

    printf(" Graphics pipeline created\n");
}

// Cоздать экземпляр Vulkan (связывание между программой и библиотекой Vulkan)
void InitVulkan(void)
{
    printf("Initialising Vulkan\n");

    if (EnableValidationLayers && !CheckValidationLayerSupport())
    {
        fprintf(stderr, "ERROR: Validation layers are not available");
        exit(1);
    }

    // Указываем информацию о программе для оптимизации программы драйвером и создания экземпляра
    VkApplicationInfo AppInfo = {};
    AppInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    AppInfo.pApplicationName = "BitLoom";
    AppInfo.applicationVersion = VK_MAKE_VERSION(1, 3, 0);
    AppInfo.pEngineName = "BitLoom Engine";
    AppInfo.engineVersion = VK_MAKE_VERSION(1, 3, 0);
    AppInfo.apiVersion = VK_API_VERSION_1_3;

    // Информация о том, какие слои валидации и глобальные расширения использовать
    VkInstanceCreateInfo InstanceCreateInfo = {};
    InstanceCreateInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    InstanceCreateInfo.pApplicationInfo = &AppInfo;

    // Включаем их
    InstanceCreateInfo.ppEnabledExtensionNames =
        GetRequiredExtensions(&InstanceCreateInfo.enabledExtensionCount);

    for (uint32_t i = 0; i < InstanceCreateInfo.enabledExtensionCount; i++)
    {
        printf("Extension: %s\n", InstanceCreateInfo.ppEnabledExtensionNames[i]);
    }

    VkDebugUtilsMessengerCreateInfoEXT DebugCreateInfo = {};

    if (EnableValidationLayers)
    {
        InstanceCreateInfo.enabledLayerCount = NUM_VALIDATION_LAYERS;
        InstanceCreateInfo.ppEnabledLayerNames = ValidationLayers;

        PopulateDebugMessengerCreateInfo(&DebugCreateInfo);
        InstanceCreateInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT*) &DebugCreateInfo;
    }
    else
    {
        InstanceCreateInfo.enabledLayerCount = 0;
        InstanceCreateInfo.pNext = NULL;
    }

    // Создаем экземпляр Vulkan
    if (vkCreateInstance(&InstanceCreateInfo, NULL, &Instance) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create instance!");
        exit(1);
    }

    // Создать отладочный мессенджер (информатор сообщений слоев валидации для Vulkan)
    if (EnableValidationLayers)
    {
        VkDebugUtilsMessengerCreateInfoEXT DebugMessengerCreateInfo;
        PopulateDebugMessengerCreateInfo(&DebugMessengerCreateInfo);

        PFN_vkCreateDebugUtilsMessengerEXT Func = (PFN_vkCreateDebugUtilsMessengerEXT)
                vkGetInstanceProcAddr(Instance, "vkCreateDebugUtilsMessengerEXT");

        if (Func == NULL)
        {
            fprintf(stderr, "failed to get vkCreateDebugUtilsMessengerEXT function pointer\n");
            exit(VK_ERROR_EXTENSION_NOT_PRESENT);
        }
    }

    if (!SDL_Vulkan_CreateSurface(Window, Instance, NULL, &Surface))
    {
        fprintf(stderr, "failed to create window surface!");
        exit(1);
    }

    // Выбираем подходящую видеокарту (аля устройство, Device)
    PhysicalDevice = PickPhysicalDevice();

    if (PhysicalDevice == VK_NULL_HANDLE)
    {
        fprintf(stderr, "failed to find a suitable GPU for Vulkan.\n");
        exit(1);
    }

    // Создать логическое устройство (приложить информацию о возможностях видеокарты)

    // Процесс создания логического устройства
    // Получим информацию об очереди
    QueueFamilyIndices PhysicalIndices = FindQueueFamilies(PhysicalDevice);

    // FIXME иногда семьи могут быть одинаковы
    uint32_t UniqueQueueFamilies[2] = { PhysicalIndices.GraphicsFamily,
                                        PhysicalIndices.PresentFamily
                                      };
    uint32_t NumUniqueQueueFamilies = UniqueQueueFamilies[0] == UniqueQueueFamilies[1] ? 1 : 2;
    VkDeviceQueueCreateInfo* QueueCreateInfos = malloc(sizeof(VkDeviceQueueCreateInfo)
            * NumUniqueQueueFamilies);

    float QueuePriority = 1.0f; // Приоритет очереди (от 0 до 1)

    // Информация о нобходимых количествах очередей для одного семейства
    for (uint32_t i = 0; i < NumUniqueQueueFamilies; i++)
    {
        VkDeviceQueueCreateInfo QueueCreateInfo = {};
        QueueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        QueueCreateInfo.queueFamilyIndex = UniqueQueueFamilies[i];
        QueueCreateInfo.queueCount = 1;
        QueueCreateInfo.pQueuePriorities = &QueuePriority; // Даем значение приоритета очереди
        QueueCreateInfos[i] = QueueCreateInfo;
    }

    // Если надо выключить ^
    // SamplerInfo.anisotropyEnable = VK_FALSE;
    // SamplerInfo.maxAnisotropy = 1.0f;

    // Индексирование дескрипторов помогает сделать массив текстур
    VkPhysicalDeviceDescriptorIndexingFeatures DescriptorIndexingFeatures = {};
    DescriptorIndexingFeatures.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES;
    DescriptorIndexingFeatures.pNext = NULL;

        // Указание используемых возможностей устройства
    VkPhysicalDeviceFeatures DeviceFeatures = {};
    DeviceFeatures.samplerAnisotropy = VK_TRUE; // Анизотропная фильтрация текстур

    // Не юниформная (non-uniform) индексация
    DescriptorIndexingFeatures.shaderSampledImageArrayNonUniformIndexing = VK_TRUE;
    DescriptorIndexingFeatures.runtimeDescriptorArray = VK_TRUE;
    DescriptorIndexingFeatures.descriptorBindingVariableDescriptorCount = VK_TRUE;
    DescriptorIndexingFeatures.descriptorBindingPartiallyBound = VK_TRUE;

    // Создание логического устройства
    VkDeviceCreateInfo CreateInfo = {};
    CreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;

    CreateInfo.pNext = &DescriptorIndexingFeatures;
    // Информация об очередях и возможностях видеокарты
    CreateInfo.queueCreateInfoCount = NumUniqueQueueFamilies;
    CreateInfo.pQueueCreateInfos = QueueCreateInfos;
    CreateInfo.pEnabledFeatures = &DeviceFeatures;

    // Параметры устройства
    CreateInfo.enabledExtensionCount = NUM_DEVICE_EXTENSIONS;
    CreateInfo.ppEnabledExtensionNames = DeviceExtensions;

    // Ради совместимости с разными устройствами
    if (EnableValidationLayers)
    {
        CreateInfo.enabledLayerCount = NUM_VALIDATION_LAYERS;
        CreateInfo.ppEnabledLayerNames = ValidationLayers;
    }
    else
    {
        CreateInfo.enabledLayerCount = 0;
    }

    // Создаем логическое устройство
    if (vkCreateDevice(PhysicalDevice, &CreateInfo, NULL, &Device) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create logical device!\n");
        exit(1);
    }

    free(QueueCreateInfos);

    // Получаем информацию о графической очереди
    vkGetDeviceQueue(Device, PhysicalIndices.GraphicsFamily, 0, &GraphicsQueue);
    vkGetDeviceQueue(Device, PhysicalIndices.PresentFamily, 0, &PresentQueue);

    // Создаем swapchain, то есть буфер кадров
    CreateSwapChain();
    CreateImageViews();

    VkAttachmentDescription ColorAttachment = {};
    ColorAttachment.format = SwapChainImageFormat;
    ColorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
    ColorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    ColorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    ColorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    ColorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    ColorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    ColorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference ColorAttachmentRef = {};
    ColorAttachmentRef.attachment = 0;
    ColorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkSubpassDescription Subpass = {};
    Subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    Subpass.colorAttachmentCount = 1;
    Subpass.pColorAttachments = &ColorAttachmentRef;

    VkSubpassDependency Dependency = {};
    Dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
    Dependency.dstSubpass = 0;
    Dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    Dependency.srcAccessMask = 0;
    Dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    Dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

    VkRenderPassCreateInfo RenderPassInfo = {};
    RenderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    RenderPassInfo.attachmentCount = 1;
    RenderPassInfo.pAttachments = &ColorAttachment;
    RenderPassInfo.subpassCount = 1;
    RenderPassInfo.pSubpasses = &Subpass;
    RenderPassInfo.dependencyCount = 1;
    RenderPassInfo.pDependencies = &Dependency;

    if (vkCreateRenderPass(Device, &RenderPassInfo, NULL, &RenderPass) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create render pass!\n");
        exit(1);
    }

    printf(" Render pass created\n");

    // TODO: создать функцию CreateDescriptorSetLayout()

    VkDescriptorSetLayoutBinding UBOLayoutBinding = {}; // Бинд для uniform buffer layout
    UBOLayoutBinding.binding = 1;
    UBOLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    UBOLayoutBinding.descriptorCount = 1;
    UBOLayoutBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    UBOLayoutBinding.pImmutableSamplers = NULL;

    VkDescriptorSetLayoutBinding SamplerLayoutBinding = {}; // Для текстур
    SamplerLayoutBinding.binding = 2;
    SamplerLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    SamplerLayoutBinding.descriptorCount = TEXTURE_ELEMENTS;
    SamplerLayoutBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    SamplerLayoutBinding.pImmutableSamplers = NULL;

    VkDescriptorSetLayoutBinding Bindings[2] = { UBOLayoutBinding, SamplerLayoutBinding };

    VkDescriptorBindingFlags BindingFlags[] = {
        VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT, VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT
    };

    VkDescriptorSetLayoutBindingFlagsCreateInfo BindingFlagsInfo = {};
    BindingFlagsInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO;
    BindingFlagsInfo.pBindingFlags = BindingFlags;
    BindingFlagsInfo.bindingCount = sizeof(BindingFlags) / sizeof(VkDescriptorBindingFlags);

    VkDescriptorSetLayoutCreateInfo LayoutInfo = {};
    LayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    LayoutInfo.bindingCount = sizeof(Bindings) / sizeof(VkDescriptorSetLayoutBinding);
    LayoutInfo.pBindings = Bindings;
    LayoutInfo.pNext = &BindingFlagsInfo;

    if (vkCreateDescriptorSetLayout(Device, &LayoutInfo, NULL, &DescriptorSetLayout)
            != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create descriptor set layout\n");
        exit(1);
    }

    // Графический конвейер
    CreateGraphicsPipeline();

    // Создаем буфер кадра
    CreateFramebuffers();
    // Создаем пул команд
    VkCommandPoolCreateInfo CommandPoolInfo = {};
    CommandPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    CommandPoolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    CommandPoolInfo.queueFamilyIndex = PhysicalIndices.GraphicsFamily;

    if (vkCreateCommandPool(Device, &CommandPoolInfo, NULL, &CommandPool) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create command pool!\n");
        exit(1);
    }

    // Для текстур
    CreateTextureImage();
    CreateTextureImageViews();
    CreateTextureSampler();

    // Создаем вершинный буфер
    VkDeviceSize BufferSize = sizeof(Vertices[0]) * NUM_VERTICES;

    VkBuffer StagingBuffer;
    VkDeviceMemory StagingBufferMemory;
    CreateBuffer(
        BufferSize,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &StagingBuffer,
        &StagingBufferMemory);

    void *Data;
    vkMapMemory(Device, StagingBufferMemory, 0, BufferSize, 0, &Data);
    memcpy(Data, Vertices, (size_t) BufferSize);
    vkUnmapMemory(Device, StagingBufferMemory);

    CreateBuffer(
        BufferSize,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        &VertexBuffer,
        &VertexBufferMemory);

    // Копируем промежуточный буфер в буфер вершин
    CopyBuffer(StagingBuffer, VertexBuffer, BufferSize);

    vkDestroyBuffer(Device, StagingBuffer, NULL);
    vkFreeMemory(Device, StagingBufferMemory, NULL);

    // Создаем индексный буфер
    VkDeviceSize IndexBufferSize = sizeof(VertexIndices[0]) * NUM_VERTEX_INDICES;

    VkBuffer StagingIndexBuffer;
    VkDeviceMemory StagingIndexBufferMemory;
    CreateBuffer(
        IndexBufferSize,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &StagingIndexBuffer,
        &StagingIndexBufferMemory);

    void *IndexData;
    vkMapMemory(Device, StagingIndexBufferMemory, 0, IndexBufferSize, 0, &IndexData);
    memcpy(IndexData, VertexIndices, (size_t) IndexBufferSize);
    vkUnmapMemory(Device, StagingIndexBufferMemory);

    CreateBuffer(
        IndexBufferSize,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        &IndexBuffer,
        &IndexBufferMemory);

    // Копируем промежуточный буфер в индексный
    CopyBuffer(StagingIndexBuffer, IndexBuffer, IndexBufferSize);

    vkDestroyBuffer(Device, StagingIndexBuffer, NULL);
    vkFreeMemory(Device, StagingIndexBufferMemory, NULL);

    // Юниформ-буферы (изменение переменных в шейдерах)
    VkDeviceSize UniformBuffersize = sizeof(UniformBufferObject);

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        CreateBuffer(
            UniformBuffersize,
            VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &UniformBuffers[i],
            &UniformBuffersMemory[i]);

        // Копируем буферную память в нее данные вершин
        vkMapMemory(Device, UniformBuffersMemory[i], 0, UniformBuffersize, 0,
                    &UniformBuffersMapped[i]);
    }

    // Создаем дескрипторный пул
    VkDescriptorPoolSize DescPoolSize[2] = {};
    DescPoolSize[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    DescPoolSize[0].descriptorCount = MAX_FRAMES_IN_FLIGHT * TEXTURE_ELEMENTS;
    DescPoolSize[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    DescPoolSize[1].descriptorCount = MAX_FRAMES_IN_FLIGHT * TEXTURE_ELEMENTS;

    VkDescriptorPoolCreateInfo DescPoolInfo = {};
    DescPoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    DescPoolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
    DescPoolInfo.poolSizeCount = sizeof(DescPoolSize) / sizeof(VkDescriptorPoolSize);
    DescPoolInfo.pPoolSizes = DescPoolSize;
    DescPoolInfo.maxSets = MAX_FRAMES_IN_FLIGHT;

    if (vkCreateDescriptorPool(Device, &DescPoolInfo, NULL, &DescriptorPool) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to create descriptor pool!\n");
        exit(1);
    }

    // Создаем наборы дескрипторов
    VkDescriptorSetLayout DescriptorLayouts[MAX_FRAMES_IN_FLIGHT] = {};

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        DescriptorLayouts[i] = DescriptorSetLayout;
    }

    uint32_t Counts[2] = { TEXTURE_ELEMENTS, MAX_FRAMES_IN_FLIGHT };
    VkDescriptorSetVariableDescriptorCountAllocateInfo SetCounts[2] = {};
    SetCounts[0].sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO;
    SetCounts[0].descriptorSetCount = 1;
    SetCounts[0].pDescriptorCounts = Counts;
    SetCounts[1].sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO;
    SetCounts[1].descriptorSetCount = 2;
    SetCounts[1].pDescriptorCounts = Counts;

    VkDescriptorSetAllocateInfo DescriptorAllocInfo = {};
    DescriptorAllocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    DescriptorAllocInfo.descriptorPool = DescriptorPool;
    DescriptorAllocInfo.descriptorSetCount = 2;
    DescriptorAllocInfo.pSetLayouts = DescriptorLayouts;
    DescriptorAllocInfo.pNext = &SetCounts;

    if (vkAllocateDescriptorSets(Device, &DescriptorAllocInfo, DescriptorSets) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to allocate descriptor sets!\n");
        exit(1);
    }

    VkDescriptorImageInfo ImageInfo[TEXTURE_ELEMENTS] = {};

    for (int s = 0; s < TEXTURE_ELEMENTS; s++)
    {
        ImageInfo[s].imageView = TextureImageViews[s];
        ImageInfo[s].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        ImageInfo[s].sampler = TextureSampler;
    }

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        VkDescriptorBufferInfo BufferInfo = {};
        BufferInfo.buffer = UniformBuffers[i];
        BufferInfo.offset = 0;
        BufferInfo.range = sizeof(UniformBufferObject);

        VkWriteDescriptorSet DescriptorWrite[2] = {};

        DescriptorWrite[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        DescriptorWrite[0].dstSet = DescriptorSets[i];
        DescriptorWrite[0].dstBinding = 1;
        DescriptorWrite[0].dstArrayElement = 0;
        DescriptorWrite[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        DescriptorWrite[0].descriptorCount = 1;
        DescriptorWrite[0].pBufferInfo = &BufferInfo;

        DescriptorWrite[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        DescriptorWrite[1].dstSet = DescriptorSets[i];
        DescriptorWrite[1].dstBinding = 2;
        DescriptorWrite[1].dstArrayElement = 0;
        DescriptorWrite[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        DescriptorWrite[1].descriptorCount = TEXTURE_ELEMENTS;
        DescriptorWrite[1].pImageInfo = ImageInfo;

        vkUpdateDescriptorSets(Device, 2, DescriptorWrite, 0, NULL);
    }

    // Создаем командные буферы
    VkCommandBufferAllocateInfo BufAllocInfo = {};
    BufAllocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    BufAllocInfo.commandPool = CommandPool;
    BufAllocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    BufAllocInfo.commandBufferCount = CommandBuffersCount;

    if (vkAllocateCommandBuffers(Device, &BufAllocInfo, CommandBuffers) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to allocate command buffers!\n");
        exit(1);
    }

    // Создаем семафоры
    VkSemaphoreCreateInfo SemaphoreInfo = {};
    SemaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    VkFenceCreateInfo FenceInfo = {};
    FenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    FenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        if (vkCreateSemaphore(Device, &SemaphoreInfo, NULL, &ImageAvailableSemaphores[i])
                != VK_SUCCESS ||
                vkCreateSemaphore(Device, &SemaphoreInfo, NULL, &RenderFinishedSemaphores[i])
                != VK_SUCCESS ||
                vkCreateFence(Device, &FenceInfo, NULL, &InFlightFences[i]) != VK_SUCCESS)
        {

            fprintf(stderr, "Failed to create synchronization objects for a frame\n");
            exit(1);
        }
    }

    printf("Init complete\n");
}

void RecordCommandBuffer(VkCommandBuffer CommandBuffer, int ImageIndex)
{
    VkCommandBufferBeginInfo BeginInfo = {};
    BeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

    if (vkBeginCommandBuffer(CommandBuffer, &BeginInfo) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to begin recording command buffer!\n");
        exit(1);
    }

    VkRenderPassBeginInfo RenderPassInfo = {};
    RenderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    RenderPassInfo.renderPass = RenderPass;
    RenderPassInfo.framebuffer = SwapChainFramebuffers[ImageIndex];
    RenderPassInfo.renderArea.offset.x = 0;
    RenderPassInfo.renderArea.offset.y = 0;
    RenderPassInfo.renderArea.extent = SwapChainExtent;

    VkClearValue ClearColor = {{{ 0.0f, 0.0f, 0.0f, 1.0f }}};
    RenderPassInfo.clearValueCount = 1;
    RenderPassInfo.pClearValues = &ClearColor;

    vkCmdBeginRenderPass(CommandBuffer, &RenderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

    vkCmdBindPipeline(CommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, GraphicsPipeline);

    VkBuffer VertexBuffers[] = { VertexBuffer };
    VkDeviceSize offsets[1] = { 0 };
    vkCmdBindVertexBuffers(CommandBuffer, 0, 1, VertexBuffers, offsets);

    vkCmdBindIndexBuffer(CommandBuffer, IndexBuffer, 0, VK_INDEX_TYPE_UINT16);

    VkViewport Viewport = {};
    Viewport.x = 0.0f;
    Viewport.y = 0.0f;
    Viewport.width = (float) SwapChainExtent.width;
    Viewport.height = (float) SwapChainExtent.height;
    Viewport.minDepth = 0.0f;
    Viewport.maxDepth = 1.0f;
    vkCmdSetViewport(CommandBuffer, 0, 1, &Viewport);

    VkRect2D Scissor = {};
    Scissor.offset.x = 0;
    Scissor.offset.y = 0;
    Scissor.extent = SwapChainExtent;
    vkCmdSetScissor(CommandBuffer, 0, 1, &Scissor);

    // Биндим дескриптор для обновления юниформ-буфера
    vkCmdBindDescriptorSets(CommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, PipelineLayout, 0,
                            1, &DescriptorSets[CurrentFrame], 0, NULL);

    // Рисуем
    vkCmdDrawIndexed(CommandBuffer, NUM_VERTEX_INDICES, 1, 0, 0, 0);

    // Проходим рендеринг
    vkCmdEndRenderPass(CommandBuffer);

    if (vkEndCommandBuffer(CommandBuffer) != VK_SUCCESS)
    {
        fprintf(stderr, "failed to record command buffer!\n");
        exit(1);
    }
}

void DrawFrame()
{
    vkWaitForFences(Device, 1, &InFlightFences[CurrentFrame], VK_TRUE, UINT64_MAX);

    uint32_t ImageIndex;
    VkResult Result = vkAcquireNextImageKHR(Device, SwapChain, UINT64_MAX,
        ImageAvailableSemaphores[CurrentFrame], VK_NULL_HANDLE, &ImageIndex);

    if (Result == VK_ERROR_OUT_OF_DATE_KHR)
    {
        printf("Couldn't acquire swap chain image - recreating swap chain\n");
        RecreateSwapChain();
        return;
    }
    else
        if (Result != VK_SUCCESS && Result != VK_SUBOPTIMAL_KHR)
    {
        fprintf(stderr, "Failed to acquire swap chain image\n");
        exit(1);
    }

    vkResetFences(Device, 1, &InFlightFences[CurrentFrame]);

    vkResetCommandBuffer(CommandBuffers[CurrentFrame], /*VkCommandBufferResetFlagBits*/ 0);

    // Записываем наши команды отрисовки в командный буфер
    RecordCommandBuffer(CommandBuffers[CurrentFrame], ImageIndex);

//  uint64_t ticks = SDL_GetTicksNS();
//  double t = SDL_NS_TO_SECONDS((double) ticks);

    // Обновляем юниформ-буфер (Передача переменных в шейдер)
    UniformBufferObject UBO = {};

    UBO.EngineStatus = EngineShaderStatus;

    for (int i = 0; i < ObjectsCount; i++)
    {
        for (int xc = 0; xc < 21; xc++)
        {
            UBO.ObjectMaps[i][xc] = Object[i][xc];
        }
    }

    if (EngineShaderStatus == 1)
    {
        UBO.WindowWidth = SDL_Width;
        UBO.WindowHeight = SDL_Height;
    }

    if (EngineShaderStatus == 2)
    {
        UBO.MenuButtonsPos = MenuButtonsPos;
        UBO.WindowWidth = SDL_Width;
        UBO.WindowHeight = SDL_Height;
        UBO.MenuWindowMode = MenuWindowMode;
    }

    if (EngineShaderStatus == 3)
    {
        UBO.PlayerPosXYZ[0] = PlayerPosX;
        UBO.PlayerPosXYZ[1] = PlayerPosY;
        UBO.PlayerPosXYZ[2] = PlayerPosZ;

        UBO.CamRotationY = CamRotationX;
        UBO.CamRotationX = CamRotationY;

        UBO.WindowWidth = SDL_Width;
        UBO.WindowHeight = SDL_Height;

        UBO.ObjectsCount = ObjectsCount;
    }

    memcpy(UniformBuffersMapped[CurrentFrame], &UBO, sizeof(UBO));

    VkSubmitInfo SubmitInfo = {};
    SubmitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    VkSemaphore WaitSemaphores[]      = { ImageAvailableSemaphores[CurrentFrame] };
    VkPipelineStageFlags WaitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
    SubmitInfo.waitSemaphoreCount     = 1;
    SubmitInfo.pWaitSemaphores        = WaitSemaphores;
    SubmitInfo.pWaitDstStageMask      = WaitStages;

    SubmitInfo.commandBufferCount = 1;
    SubmitInfo.pCommandBuffers = &CommandBuffers[CurrentFrame];

    VkSemaphore SignalSemaphores[] = { RenderFinishedSemaphores[CurrentFrame] };
    SubmitInfo.signalSemaphoreCount = 1;
    SubmitInfo.pSignalSemaphores = SignalSemaphores;

    if (vkQueueSubmit(GraphicsQueue, 1, &SubmitInfo, InFlightFences[CurrentFrame]) !=
            VK_SUCCESS)
    {
        fprintf(stderr, "Failed to submit draw command buffer");
        exit(1);
    }

    VkPresentInfoKHR PresentInfo = {};
    PresentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

    PresentInfo.waitSemaphoreCount = 1;
    PresentInfo.pWaitSemaphores = SignalSemaphores;

    VkSwapchainKHR SwapChains[] = { SwapChain };
    PresentInfo.swapchainCount = 1;
    PresentInfo.pSwapchains = SwapChains;
// ...
    PresentInfo.pImageIndices = &ImageIndex;

    Result = vkQueuePresentKHR(PresentQueue, &PresentInfo);

    if (Result == VK_ERROR_OUT_OF_DATE_KHR || Result == VK_SUBOPTIMAL_KHR || FramebufferResized)
    {
        printf("Couldn't present swap chain image - recreating swap chain\n");
        FramebufferResized = false;
        RecreateSwapChain();

    }
    else
        if (Result != VK_SUCCESS)
    {
        fprintf(stderr, "failed to present swap chain image!\n");
        exit(1);
    }

    CurrentFrame = (CurrentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
}

void CleanupVulkan(void)
{
    printf("Cleaning up Vulkan\n");

    CleanupSwapChain();

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        vkDestroyBuffer(Device, UniformBuffers[i], NULL);
        vkFreeMemory(Device, UniformBuffersMemory[i], NULL);
    }

    for (int i = 0; i < TEXTURE_ELEMENTS; i++)
    {
        vkDestroyImage(Device, TextureImage[i], NULL);
        vkFreeMemory(Device, TextureImageMemory[i], NULL);
        vkDestroyImageView(Device, TextureImageViews[i], NULL);
    }

    vkDestroySampler(Device, TextureSampler, NULL);

    vkDestroyDescriptorPool(Device, DescriptorPool, NULL);

    vkDestroyDescriptorSetLayout(Device, DescriptorSetLayout, NULL);

    vkDestroyBuffer(Device, VertexBuffer, NULL);
    vkFreeMemory(Device, VertexBufferMemory, NULL);

    vkDestroyBuffer(Device, IndexBuffer, NULL);
    vkFreeMemory(Device, IndexBufferMemory, NULL);

    vkDestroyPipeline(Device, GraphicsPipeline, NULL);
    vkDestroyPipelineLayout(Device, PipelineLayout, NULL);

    vkDestroyRenderPass(Device, RenderPass, NULL);

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        vkDestroySemaphore(Device, RenderFinishedSemaphores[i], NULL);
        vkDestroySemaphore(Device, ImageAvailableSemaphores[i], NULL);
        vkDestroyFence(Device, InFlightFences[i], NULL);
    }

    vkDestroyCommandPool(Device, CommandPool, NULL);

    vkDestroyDevice(Device, NULL);

    if (EnableValidationLayers)
    {
        PFN_vkDestroyDebugUtilsMessengerEXT Func = (PFN_vkDestroyDebugUtilsMessengerEXT)
                vkGetInstanceProcAddr(Instance, "vkDestroyDebugUtilsMessengerEXT");
        if (Func != NULL) Func(Instance, DebugMessenger, NULL);
    }

    vkDestroySurfaceKHR(Instance, Surface, NULL);
    vkDestroyInstance(Instance, NULL);
}

int main(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL initialization failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_WindowFlags Window_flags = SDL_WINDOW_VULKAN | SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE;
    Window = SDL_CreateWindow(GAMENAME, WIDTH, HEIGHT, Window_flags);

    if (!Window)
    {
        printf("Window creation failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_SetWindowPosition(Window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    printf("SDL Window created\n");

    InitVulkan();

    SDL_ShowWindow(Window);

    Uint64 StartTime, FrameTime, LastTicks;
    LastTicks = SDL_GetTicks();

    bool Running = true;
    SDL_Event event;

  //  float SpeedX, SpeedY, SpeedZ;

    float MenuWhichButtonSelected = 1; float ToAddCoordinates;
    bool ChangeMenuButtonProcessR, ChangeMenuButtonProcessL = NULL;

    // Работа движка
    while (Running)
    {
        StartTime = SDL_GetTicks();

        float DeltaTime = (StartTime - LastTicks) * 0.001f;
        LastTicks = StartTime;

      //  SpeedX *= 0.8;
    //    SpeedY *= 0.8;
      //  SpeedZ *= 0.8;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                Running = false;
            else
                if (event.type == SDL_EVENT_MOUSE_WHEEL)
            {
                // Прокрутка меню колесом мыши
                if (event.wheel.y < 0 && MenuWhichButtonSelected != 5 &&
                            !ChangeMenuButtonProcessR)
                {
                    MenuWhichButtonSelected++;
                    ChangeMenuButtonProcessR = true;
                }
                if (event.wheel.y > 0 && MenuWhichButtonSelected != 1 &&
                            !ChangeMenuButtonProcessL)
                {
                    MenuWhichButtonSelected--;
                    ChangeMenuButtonProcessL = true;
                }
            }
            else
                if (event.type == SDL_EVENT_KEY_DOWN)
            {
                if (EngineShaderStatus == 2)
                {
                    if (event.key.key == SDLK_RIGHT && MenuWhichButtonSelected != 5 &&
                            !ChangeMenuButtonProcessR)
                    {
                        MenuWhichButtonSelected++;
                        ChangeMenuButtonProcessR = true;
                    }

                    if (event.key.key == SDLK_LEFT && MenuWhichButtonSelected != 1 &&
                            !ChangeMenuButtonProcessL)
                    {
                        MenuWhichButtonSelected--;
                        ChangeMenuButtonProcessL = true;
                    }
                }

                if (EngineShaderStatus == 3)
                {
                    if (event.key.key == SDLK_W)
                        W_holding = true;

                    if (event.key.key == SDLK_A)
                        A_holding = true;

                    if (event.key.key == SDLK_S)
                        S_holding = true;

                    if (event.key.key == SDLK_D)
                        D_holding = true;

                    if (event.key.key == SDLK_SPACE)
                        Space_holding = true;
                }

                if (event.key.key == SDLK_SPACE)
                {
                    // Выбор кнопки в меню

                    MenuWindowMode = MenuWhichButtonSelected;

                    if (MenuWhichButtonSelected == 5)
                        exit(0);
                }
            }
            else
                if (event.key.key == SDLK_ESCAPE)
            {
                MenuWindowMode = 0;
                EngineShaderStatus = 2; // Назад в меню
            }
            else
                if (event.type == SDL_EVENT_KEY_UP)
            {
                if (EngineShaderStatus == 3)
                {
                    if (event.key.key == SDLK_W)
                        W_holding = false;
                    if (event.key.key == SDLK_W)
                        W_holding = false;
                    if (event.key.key == SDLK_A)
                        A_holding = false;
                    if (event.key.key == SDLK_S)
                        S_holding = false;
                    if (event.key.key == SDLK_D)
                        D_holding = false;
                    if (event.key.key == SDLK_SPACE)
                        Space_holding = false;
                    if (event.key.key == SDLK_W)
                        W_holding = false;
                    if (event.key.key == SDLK_E)
                        PlayerPosY += 1;
                    if (event.key.key == SDLK_Q)
                        PlayerPosY -= 1;
                    }
                }
                else
                    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
                {
                    if (event.button.button == SDL_BUTTON_LEFT)
                    {
                        SDL_GetMouseState(&CurFirstPosX, &CurFirstPosY);
                                
                        CurChangedPosX = ConvertScreenCoordX(CurFirstPosX, SDL_Width, 
                                        SDL_Height);
                                
                        CurChangedPosY = ConvertScreenCoordY(CurFirstPosY, SDL_Width, 
                                        SDL_Height);


                        if (EngineShaderStatus == 2)
                        {
                            MenuWindowMode = MenuWhichButtonSelected;

                            // Обработка мыши в окне из меню
                            if (MenuWindowMode == 1)
                            {
                                if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.3, 0.1, -0.5, -0.4))
                                {
                                        EngineShaderStatus = 3;
                                }

                                if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.1, 0.1, 0.5, 0.1))
                                {
                                        MenuWindowMode = 0;
                                }
                            }

                            if (MenuWhichButtonSelected == 5)
                                exit(0);
                        }
                        if (EngineShaderStatus == 3)
                        {
                            if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.2, 0.2, -0.9, 0.9))
                            {
                                Cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_EW_RESIZE);
                                SDL_SetCursor(Cursor);
                                ButtonXSelected = true;
                            }

                            if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.2, 0.2, -0.7, 0.9))
                            {
                                                                Cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_EW_RESIZE);
                                SDL_SetCursor(Cursor);
                                ButtonYSelected = true;
                            }

                            if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.2, 0.2, -0.5, 0.9))
                            {
                                                                Cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_EW_RESIZE);
                                SDL_SetCursor(Cursor);
                                ButtonZSelected = true;
                            }

                            if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.2, 0.2, -0.3, 0.9))
                            {
                                RotateXSelected = true;
                                SDL_Log("Нажато поворот x");
                                Object[0][1] = Object[0][1] + 1;
                            }

                            if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.2, 0.2, -0.1, 0.9))
                            {
                                RotateYSelected = true;
                                SDL_Log("Нажато поворот y");
                                Object[0][1] = Object[0][1] + 1;
                            }

                            if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.2, 0.2, 0.1, 0.9))
                            {
                                RotateZSelected = true;
                                SDL_Log("Нажато поворот z");
                                Object[0][1] = Object[0][1] + 1;
                            }

                            if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.2, 0.2, 0.3, 0.9))
                            {
                                RotateXSelected = true;
                                Object[0][1] = Object[0][1] + 1;
                            }

                            if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.2, 0.2, 0.5, 0.9))
                            {
                                RotateYSelected = true;
                                Object[0][1] = Object[0][1] + 1;
                            }

                    /*        if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                            0.2, 0.2, 0.7, 0.9))
                            {
                                RotateZSelected = true;
                                Object[0][1]++;
                            }
*/
                            // Создать новый обьект кнопка
                            
                            if (isMenuCreateObjectOpened)
                            {
                                if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                                0.1, 0.1, -0.8, 0.7))
                                {
                                  isMenuCreateObjectOpened = false;
                                }

                                if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                                0.2, 0.1, -0.6, 0.5))
                                {
                                    From2SelectedPoint[0] = PlayerPosX;
                                    From2SelectedPoint[1] = PlayerPosY - 1.25;
                                    From2SelectedPoint[2] = PlayerPosZ;
                                }

                                if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                                0.2, 0.1, -0.6, 0.7))
                                {
                                    From1SelectedPoint[0] = PlayerPosX;
                                    From1SelectedPoint[1] = PlayerPosY - 1.25;
                                    From1SelectedPoint[2] = PlayerPosZ;
                                }


                                if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                                0.2, 0.1, -0.6, 0.3))
                                {
                                    ObjectsCount++;
                                    Object[ObjectsCount-1][0] = 5.;
                                    Object[ObjectsCount-1][1] = From1SelectedPoint[0];
                                    Object[ObjectsCount-1][2] = From1SelectedPoint[1];
                                    Object[ObjectsCount-1][3] = From1SelectedPoint[2];
                                    Object[ObjectsCount-1][4] = 1.;
                                    Object[ObjectsCount-1][13] = 1.;
                                    Object[ObjectsCount-1][19] = 2.;
                                    Object[ObjectsCount-1][20] = 0.25;
    ;
                                }

                                if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                                0.2, 0.1, -0.6, 0.1))
                                {
                                    ObjectsCount++;
                                    Object[ObjectsCount-1][0] = 4.;
                                    Object[ObjectsCount-1][1] = From1SelectedPoint[0];
                                    Object[ObjectsCount-1][2] = From1SelectedPoint[1];
                                    Object[ObjectsCount-1][3] = From1SelectedPoint[2];
                                    // TODO Ortho - сделать чтобы у второй координаты нулевая точка была 
                                    // на позиции первой
                                    // https://learnopengl.com/Getting-Started/Coordinate-Systems
                                    Object[ObjectsCount-1][4] = From1SelectedPoint[0] - From2SelectedPoint[0];
                                    Object[ObjectsCount-1][5] = From1SelectedPoint[1] - From2SelectedPoint[1];
                                    Object[ObjectsCount-1][6] = From1SelectedPoint[2] - From2SelectedPoint[2];
    ;                               Object[ObjectsCount-1][13] = 1.;
                                    Object[ObjectsCount-1][19] = 2.;
                                    Object[ObjectsCount-1][20] = 0.25;
                                }
                            }
                            else
                            {
                                if (IsPointInsideRectangle2D(CurChangedPosX, CurChangedPosY,
                                                0.1, 0.1, -0.8, 0.7))
                                {
                                  isMenuCreateObjectOpened = true;
                                }

                            }

                            isMouse1Down = true;
                            SDL_Log("PlayerPos X: %f; Y: %f, Z %f\n", PlayerPosX, PlayerPosY,
                                PlayerPosZ);
                           //ClickOnObject();
                        }
                    }

                    if (event.button.button == SDL_BUTTON_RIGHT)
                    {
                        if (EngineShaderStatus == 3)
                        {
                            // Начать Луп Управление камерой
                            isMouse2Down = true;
                            Cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_MOVE);
                            SDL_SetCursor(Cursor);
                            SDL_GetMouseState(&CurFirstPosX, &CurFirstPosY);
                            CurFirstPosX = CurFirstPosX + CurPosToAddX * DeltaTime;
                            CurFirstPosY = CurFirstPosY + CurPosToAddY * DeltaTime;
                        }
                    }
                }
                else
                    if (event.type == SDL_EVENT_MOUSE_BUTTON_UP)
                {
                    if (EngineShaderStatus == 3)
                    {
                        Cursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_DEFAULT);
                        SDL_SetCursor(Cursor);
                        isMouse1Down = isMouse2Down = ButtonXSelected = ButtonYSelected = 
                            ButtonZSelected = false;
                    }
                }
                else
                    if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)
                {
                    // Изменение экрана
                    SDL_GetWindowSize(Window, &SDL_Width, &SDL_Height);
                    SDL_Log("Screen resized to %dx%d", SDL_Width, SDL_Height);
                    break;
                }
        }

        if (EngineShaderStatus == 2)
        {
            // Обработка режима меню

            SDL_GetMouseState(&CurFirstPosX, &CurFirstPosY);
            CurChangedPosX = ConvertScreenCoordX(CurFirstPosX, SDL_Width, SDL_Height);
            CurChangedPosY = ConvertScreenCoordY(CurFirstPosY, SDL_Width, SDL_Height);

            if (ChangeMenuButtonProcessR)
            {
                if (trunc(MenuButtonsPos) != MenuWhichButtonSelected)
                {
                    MenuButtonsPos += 1 * MenuButtonsPos * DeltaTime;
                }
                else
                {
                    ChangeMenuButtonProcessR = false;
                }
            }

            if (ChangeMenuButtonProcessL)
            {
                if (ceil(MenuButtonsPos) != MenuWhichButtonSelected)
                {
                    MenuButtonsPos -= 1 * MenuButtonsPos * DeltaTime;
                }
                else
                {
                    ChangeMenuButtonProcessL = false;
                }
            }
        }

        if (EngineShaderStatus == 3)
        {
            if (D_holding)
            {
                PlayerPosX += cos(CamRotationX) * DeltaTime;
                PlayerPosZ -= sin(CamRotationX) * DeltaTime;
            }
            if (A_holding)
            {
                PlayerPosX += -cos(CamRotationX) * DeltaTime;
                PlayerPosZ -= -sin(CamRotationX) * DeltaTime;
            }
            if (W_holding)
            {
                PlayerPosX += cos(CamRotationX - 55) * DeltaTime;
            // Чтобы летать ->
                PlayerPosY += CamRotationY * DeltaTime;
                PlayerPosZ -= sin(CamRotationX - 55) * DeltaTime;
            }
            if (S_holding)
            {
                PlayerPosX += cos(CamRotationX + 55) * DeltaTime;
                PlayerPosY -= CamRotationY * DeltaTime;
                PlayerPosZ -= sin(CamRotationX + 55) * DeltaTime;
            }

/*
            if (D_holding)
            {
                SpeedX += 2;

                PlayerPosX += cos(CamRotationX) + SpeedX * DeltaTime;
                PlayerPosZ -= sin(CamRotationX) + SpeedX * DeltaTime;
            }
            if (A_holding)
            {
                SpeedX -= 2;

                PlayerPosX += -cos(CamRotationX) + SpeedX * DeltaTime;
                PlayerPosZ -= -sin(CamRotationX) + SpeedX * DeltaTime;
            }
            if (W_holding)
            {
                SpeedZ += 2;

                PlayerPosX += cos(CamRotationX - 55) * DeltaTime + SpeedZ;
                PlayerPosZ -= sin(CamRotationX - 55) * DeltaTime + SpeedZ;
            }
            if (S_holding)
            {
                SpeedZ -= 2;

                PlayerPosX += cos(CamRotationX + 55) + SpeedZ * DeltaTime;
                PlayerPosZ -= sin(CamRotationX + 55) + SpeedZ * DeltaTime;


 * if (IsPointOnPlane(PlayerPosX, PlayerPosY, PlayerPosZ, 1, 1, 1, 1, 10, 50, 50,
            10, 50, 50, 1, 1) || IsPointOnPlane(PlayerPosX, PlayerPosY - 0.01, PlayerPosZ,
                1, 1, 1, 1, 10, 50, 50, 10, 50, 50, 1, 1))
        {
            PlayerPosY += 0.01;
        }
        else
        {
            PlayerPosY -= 0.01;

            if (IsPointOnPlane(PlayerPosX, PlayerPosY - 0.01, PlayerPosZ, 1, 1, 1, 1, 10, 50, 50,
                        10, 50, 50, 1, 1))
            {
                PlayerPosY += 0.01;
            }
        }
        */

            if (isMouse2Down) // // Управление камерой: продолжение
            {
                SDL_GetMouseState(&CurChangedPosX, &CurChangedPosY);
                CurPosToAddX = (CurFirstPosX - CurChangedPosX) / SDL_Width / 1.5;
                CurPosToAddY = (CurFirstPosY - CurChangedPosY) / SDL_Height / 1.5;

                CamRotationX += CurPosToAddX;
                CamRotationY += CurPosToAddY;

                if (CamRotationY >= 2.2)
                    CamRotationY = 2.19999;

                if (CamRotationY < -1.5)
                    CamRotationY = -1.49999;

                if (CamRotationX >= 3.3)
                    CamRotationX = -2.99999;

                if (CamRotationX < -3)
                    CamRotationX = 3.3;
            }

            if (ButtonXSelected) // Мышка держит кнопку-тянулку X
            {
                SDL_GetMouseState(&CurChangedPosX, &CurChangedPosY);
                ToAddCoordinates = (CurFirstPosX - CurChangedPosX) / SDL_Width / 1.5;
                Object[0][1] = Object[0][1] + ToAddCoordinates;
            }

            if (ButtonYSelected) // Мышка держит кнопку-тянулку Y
            {
                SDL_GetMouseState(&CurChangedPosX, &CurChangedPosY);
                ToAddCoordinates = (CurFirstPosX - CurChangedPosX) / SDL_Width / 1.5;
                Object[0][2] = Object[0][2] + ToAddCoordinates;
            }

            if (ButtonZSelected) // Мышка держит кнопку-тянулку Z
            {
                SDL_GetMouseState(&CurChangedPosX, &CurChangedPosY);
                ToAddCoordinates = (CurFirstPosX - CurChangedPosX) / SDL_Width / 1.5;
                Object[0][3] = Object[0][3] + ToAddCoordinates;
            }
        }

        DrawFrame();
//      FrameTime = SDL_GetTicks()-StartTime;
//      FPS = (FrameTime > 0) ? 1000 / FrameTime : 0;
    }

    vkDeviceWaitIdle(Device);
    CleanupVulkan();
}

// TODO:
// 1. Ortho
// 2. выделение
// 3. поворот
// итд
