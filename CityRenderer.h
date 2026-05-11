#ifndef CITYRENDERER_H
#define CITYRENDERER_H

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <string>
#include <cmath>
#include <fstream>  // For CSV-based overlays
#include <ctime>
#include <cstdio>
#include <sstream>
#include <iomanip>

#include "DataStructures.h"
#include "Utils.h"
#include "EducationModule.h"
#include "MedicalModule.h"
#include "CommercialModule.h"
#include "PublicFacilitiesModule.h"
#include "PopulationModule.h"
#include "BonusModule.h"

using namespace std;

// Forward declarations
class SchoolTreeNode;
class TreeNode;  // Forward declaration for NaryTree nodes

// ============================================================================
// CITY RENDERER - SPLIT-SCREEN CONTROL CENTER DASHBOARD
// ============================================================================

class CityRenderer {
private:
    // ---------------------------------------------------------------------
    // Core window & camera
    // ---------------------------------------------------------------------
    sf::RenderWindow* window;
    sf::View mapView;           // Camera for the right-side map

    // Sidebar layout
    float sidebarWidthFraction; // 0.25 (25%)
    float sidebarCurrentOffset; // For slide-in/out animation
    bool sidebarVisible;

    // Timing
    sf::Clock frameClock;

    // ---------------------------------------------------------------------
    // Data references
    // ---------------------------------------------------------------------
    Graph* transportGraph;
    HashTable* busTable;
    EducationModule* eduModule;
    MedicalModule* medModule;
    CommercialModule* commModule;
    PublicFacilitiesModule* pubModule;
    PopulationModule* popModule;
    
    // ---------------------------------------------------------------------
    // Coordinate mapping (Graph vertex -> 2D map coordinate)
    // ---------------------------------------------------------------------
    struct NodeCoord {
        float x;
        float y;
        bool hasCoord;
    };

    NodeCoord* nodeCoords;
    int nodeCoordCount;
    
    // ---------------------------------------------------------------------
    // Tile-based grid system
    // ---------------------------------------------------------------------
    static const int TILE_SIZE = 64; // Size of each tile in pixels
    static const int MAX_MAP_WIDTH = 200; // Maximum map width in tiles
    static const int MAX_MAP_HEIGHT = 200; // Maximum map height in tiles
    
    // Road tile types
    enum RoadTileType {
        ROAD_NONE = 0,
        ROAD_STRAIGHT_H = 1,  // Horizontal straight
        ROAD_STRAIGHT_V = 2,  // Vertical straight
        ROAD_CORNER_TL = 3,   // Top-left corner
        ROAD_CORNER_TR = 4,   // Top-right corner
        ROAD_CORNER_BL = 5,   // Bottom-left corner
        ROAD_CORNER_BR = 6,   // Bottom-right corner
        ROAD_T_UP = 7,        // T-junction (road goes up)
        ROAD_T_DOWN = 8,      // T-junction (road goes down)
        ROAD_T_LEFT = 9,     // T-junction (road goes left)
        ROAD_T_RIGHT = 10,   // T-junction (road goes right)
        ROAD_CROSS = 11      // Four-way intersection
    };
    
    // 2D grid map: map[y][x] = RoadTileType
    RoadTileType* roadMap; // Flattened 2D array: roadMap[y * MAX_MAP_WIDTH + x]
    int mapWidth;
    int mapHeight;
    int mapOffsetX; // World coordinate offset (in tiles)
    int mapOffsetY;

    struct StopGeo {
        string nameNormalized;
        double lat = 0.0;
        double lon = 0.0;
        float x = 0.0f;
        float y = 0.0f;
    };

    StopGeo* stopGeos;
    int stopGeosCount;
    int stopGeosCapacity;

    // ---------------------------------------------------------------------
    // Assets & sprites
    // ---------------------------------------------------------------------
    sf::Texture grassTexture;
    sf::Texture roadTexture;
    sf::Texture houseTexture;
    sf::Texture schoolTexture;
    sf::Texture hospitalTexture;
    sf::Texture mallTexture;
    sf::Texture busTexture;
    sf::Font uiFont;
    
    // Tree textures (27 trees)
    sf::Texture treeTextures[27];
    bool treeLoaded[27];
    int treeCount;

    bool grassLoaded;
    bool roadLoaded;
    bool houseLoaded;
    bool schoolLoaded;
    bool hospitalLoaded;
    bool mallLoaded;
    bool busLoaded;
    bool fontLoaded;
    
    // New map assets - Ground tiles (56 variations for paths and terrain)
    sf::Texture groundTiles[56];
    bool groundTilesLoaded[56] = {false}; // Initialize all to false
    
    // Props for decorative elements
    sf::Texture propTreeLarge, propTreeMedium, propTreeSmall;
    sf::Texture propBushesLarge, propBushesMedium, propBushesSmall;
    sf::Texture propRock01, propRock02, propRock03, propRock04, propRock05;
    sf::Texture propCastleSquare, propCastleRound;
    sf::Texture propWatchtowerShort, propWatchtowerTall;
    sf::Texture propWindmill, propHouse, propWell;
    sf::Texture propTent, propCampfire;
    sf::Texture propTreasureChest, propWoodenBarrel, propWoodenCart;
    sf::Texture propWoodenBridgeH, propWoodenBridgeV;
    sf::Texture propWoodenFenceH, propWoodenFenceV;
    sf::Texture propRedBanner, propBlueBanner, propFlag;
    sf::Texture propMagicStoneTower;
    sf::Texture propTreeStumpShort, propTreeStumpTall;
    
    // Location-specific sprites from assets/sprites folder
    sf::Texture spritePIMSHospital, spriteBeaconhouse, spriteCentaurus;
    sf::Texture spriteF6SuperMarket, spriteF7Jinnah, spriteF8Kechari, spriteF10Park;
    sf::Texture spriteFaisalMosque, spriteLakeViewPark;
    sf::Texture spriteG10Markaz, spriteG9Adda, spriteBlueArea;
    sf::Texture spriteCity; // City.png
    sf::Texture spriteBackdrop; // Backdrop.png
    sf::Texture spriteBench, spriteLamp, spriteTrashcan, spriteFlowers, spriteRocks, spriteRoots, spriteCat, spriteTree;
    sf::Texture spriteStraightRoad, spriteLeftTurnRoad, spriteRightTurnRoad, spriteRoadIntersection;
    
    // Bus sprites from assets/sprites
    sf::Texture spriteBusB101, spriteBusB102, spriteBusB201, spriteBusB305, spriteBusB402;
    
    bool propTreeLargeLoaded, propTreeMediumLoaded, propTreeSmallLoaded;
    bool propBushesLargeLoaded, propBushesMediumLoaded, propBushesSmallLoaded;
    bool propRock01Loaded, propRock02Loaded, propRock03Loaded, propRock04Loaded, propRock05Loaded;
    bool propCastleSquareLoaded, propCastleRoundLoaded;
    bool propWatchtowerShortLoaded, propWatchtowerTallLoaded;
    bool propWindmillLoaded, propHouseLoaded, propWellLoaded;
    bool propTentLoaded, propCampfireLoaded;
    bool propTreasureChestLoaded, propWoodenBarrelLoaded, propWoodenCartLoaded;
    bool propWoodenBridgeHLoaded, propWoodenBridgeVLoaded;
    bool propWoodenFenceHLoaded, propWoodenFenceVLoaded;
    bool propRedBannerLoaded, propBlueBannerLoaded, propFlagLoaded;
    bool propMagicStoneTowerLoaded;
    bool propTreeStumpShortLoaded, propTreeStumpTallLoaded;
    
    // Location-specific sprite flags
    bool spritePIMSHospitalLoaded, spriteBeaconhouseLoaded, spriteCentaurusLoaded;
    bool spriteF6SuperMarketLoaded, spriteF7JinnahLoaded, spriteF8KechariLoaded, spriteF10ParkLoaded;
    bool spriteFaisalMosqueLoaded, spriteLakeViewParkLoaded;
    bool spriteG10MarkazLoaded, spriteG9AddaLoaded, spriteBlueAreaLoaded;
    bool spriteCityLoaded;
    bool spriteBackdropLoaded;
    bool spriteBenchLoaded, spriteLampLoaded, spriteTrashcanLoaded, spriteFlowersLoaded, spriteRocksLoaded, spriteRootsLoaded, spriteCatLoaded, spriteTreeLoaded;
    bool spriteStraightRoadLoaded, spriteLeftTurnRoadLoaded, spriteRightTurnRoadLoaded, spriteRoadIntersectionLoaded;
    bool spriteBusB101Loaded, spriteBusB102Loaded, spriteBusB201Loaded, spriteBusB305Loaded, spriteBusB402Loaded;
    
    // Tree placement data
    struct TreePlacement {
        float x;
        float y;
        int treeIndex; // Which tree texture (0-26)
        float scale;   // Random scale for variety
    };
    
    TreePlacement* trees;
    int treesCount;
    int treesCapacity;

    // Pre-configured sprites
    sf::Sprite grassSprite;
    sf::Sprite roadSprite;
    sf::Sprite houseSprite;
    sf::Sprite schoolSprite;
    sf::Sprite hospitalSprite;
    sf::Sprite mallSprite;
    sf::Sprite busSprite;

    // Fallback shapes
    sf::RectangleShape grassFallback;
    sf::RectangleShape roadFallback;
    sf::RectangleShape houseFallback;
    sf::RectangleShape schoolFallback;
    sf::RectangleShape hospitalFallback;
    sf::RectangleShape mallFallback;
    sf::RectangleShape busFallback;

    // ---------------------------------------------------------------------
    // Sidebar UI - Professional Command Center Design
    // ---------------------------------------------------------------------
    // ButtonCategory constants (replacing enum)
    static const int CATEGORY_TRANSPORT = 0;
    static const int CATEGORY_ESSENTIAL_SERVICES = 1;
    static const int CATEGORY_CITY_DATA = 2;
    static const int CATEGORY_COMMERCIAL = 3;
    static const int CATEGORY_SYSTEM = 4;
    
    struct ButtonSection {
        string header;
        int category = CATEGORY_TRANSPORT;
        sf::Color headerColor;
        int startIndex = 0;
        int count = 0;
    };
    
    class Button {
public:
        sf::FloatRect bounds;   // In default-view coordinates
        string label;
        int actionId;
        int category;
        sf::Color iconColor;    // Color for icon/legend square
        bool isActive;          // Currently active/clicked state

        Button() : bounds(0.f, 0.f, 0.f, 0.f), actionId(-1), 
                   category(CATEGORY_TRANSPORT), iconColor(sf::Color::White), isActive(false) {}

        bool contains(const sf::Vector2f& p) const {
            return bounds.contains(p);
        }
    };

    Button* buttons;
    int buttonsCount;
    int buttonsCapacity;
    
    ButtonSection* buttonSections;
    int buttonSectionsCount;
    
    // Slide-over result panel animation
    float resultPanelOffset;  // 0 = hidden, >0 = sliding in from right
    float resultPanelTargetOffset;
    sf::Clock resultPanelAnimationClock;

    // Simple text input widget for on-screen string input
    class TextInput {
    private:
        sf::RectangleShape box;
        sf::Text text;
        bool active;
        bool submitted;
        std::string buffer;

    public:
        TextInput() : active(false), submitted(false) {}

        void init(sf::Font* font,
                  const sf::Vector2f& pos,
                  const sf::Vector2f& size) {
            box.setSize(size);
            box.setPosition(pos);
            box.setFillColor(sf::Color(232, 212, 165, 255)); // Parchment background
            box.setOutlineThickness(3.f); // Pixel-art border
            box.setOutlineColor(sf::Color(139, 90, 43, 255)); // Brown border

            if (font) {
                text.setFont(*font);
            }
            text.setCharacterSize(28);
            text.setFillColor(sf::Color(80, 50, 20, 255)); // Dark brown text
            text.setString(""); // Set empty string first to get proper bounds
            // Center text vertically within box
            sf::FloatRect textBounds = text.getLocalBounds();
            float textX = pos.x + 6.f;
            float textY = pos.y + (size.y - textBounds.height) / 2.f - textBounds.top;
            text.setPosition(textX, textY);

            buffer.clear();
            submitted = false;
            active = false;
        }

        void setActive(bool a) {
            active = a;
            submitted = false;
            box.setOutlineColor(active
                ? sf::Color(139, 90, 43, 255) // Darker brown when active
                : sf::Color(139, 90, 43, 200)); // Lighter brown when inactive
            box.setOutlineThickness(active ? 4.f : 3.f); // Thicker border when active
        }

        bool isActive() const { return active; }

        sf::Vector2f getPosition() const {
            return box.getPosition();
        }

        void setPosition(const sf::Vector2f& pos) {
            box.setPosition(pos);
            // Center text vertically within box
            sf::Vector2f size = box.getSize();
            sf::FloatRect textBounds = text.getLocalBounds();
            float textX = pos.x + 6.f;
            float textY = pos.y + (size.y - textBounds.height) / 2.f - textBounds.top;
            text.setPosition(textX, textY);
        }

        void setSize(const sf::Vector2f& size) {
            box.setSize(size);
            // Re-center text vertically when size changes
            sf::Vector2f pos = box.getPosition();
            sf::FloatRect textBounds = text.getLocalBounds();
            float textX = pos.x + 6.f;
            float textY = pos.y + (size.y - textBounds.height) / 2.f - textBounds.top;
            text.setPosition(textX, textY);
        }

        void reset() {
            buffer.clear();
            text.setString("");
            submitted = false;
        }

        void handleEvent(const sf::Event& event, sf::RenderWindow* window) {
            if (event.type == sf::Event::TextEntered) {
                if (!active) return;
                sf::Uint32 code = event.text.unicode;
                if (code == 8) { // Backspace
                    if (!buffer.empty()) {
                        buffer.pop_back();
                        text.setString(buffer);
                        // Re-center text vertically after string update
                        sf::Vector2f pos = box.getPosition();
                        sf::Vector2f size = box.getSize();
                        sf::FloatRect textBounds = text.getLocalBounds();
                        float textX = pos.x + 6.f;
                        float textY = pos.y + (size.y - textBounds.height) / 2.f - textBounds.top;
                        text.setPosition(textX, textY);
                    }
                } else if (code >= 32 && code < 127) { // Printable ASCII
                    buffer.push_back(static_cast<char>(code));
                    text.setString(buffer);
                    // Re-center text vertically after string update
                    sf::Vector2f pos = box.getPosition();
                    sf::Vector2f size = box.getSize();
                    sf::FloatRect textBounds = text.getLocalBounds();
                    float textX = pos.x + 6.f;
                    float textY = pos.y + (size.y - textBounds.height) / 2.f - textBounds.top;
                    text.setPosition(textX, textY);
                }
            } else if (event.type == sf::Event::KeyPressed &&
                       event.key.code == sf::Keyboard::Enter) {
                if (!active) return;
                submitted = true;
                active = false;
                box.setOutlineColor(sf::Color(139, 90, 43, 200)); // Brown when inactive
                box.setOutlineThickness(3.f);
            } else if (event.type == sf::Event::MouseButtonPressed &&
                       event.mouseButton.button == sf::Mouse::Left) {
                // Convert mouse coordinates to default-view coordinates
                sf::Vector2f mp(static_cast<float>(event.mouseButton.x),
                                static_cast<float>(event.mouseButton.y));
                if (window) {
                    mp = window->mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y),
                                                   window->getDefaultView());
                }
                if (box.getGlobalBounds().contains(mp)) {
                    setActive(true);
                } else {
                    setActive(false);
                }
            }
        }

        bool consumeSubmitted(std::string& out) {
            if (!submitted) return false;
            submitted = false;
            out = buffer;
            return true;
        }

        void draw(sf::RenderWindow* targetWindow) {
            targetWindow->draw(box);
            targetWindow->draw(text);
        }
    };

    // InputMode constants (replacing enum)
    static const int INPUT_NONE = 0;
    static const int INPUT_PATH_SOURCE = 1;
    static const int INPUT_PATH_DEST = 2;
    static const int INPUT_BUS_ID = 3;
    static const int INPUT_MEDICINE_NAME = 4;
    static const int INPUT_PRODUCT_NAME = 5;
    static const int INPUT_CITIZEN_CNIC = 6;
    static const int INPUT_EMERGENCY_LOCATION = 7;
    static const int INPUT_LOCATION_NEAREST_MALL = 8;
    static const int INPUT_LOCATION_NEAREST_FACILITY = 9;
    static const int INPUT_LOCATION_NEAREST_BUS = 10;
    static const int INPUT_SCHOOL_BUS_ID = 11;
    static const int INPUT_RESPONSE_TIME_LOCATION = 12;

    int inputMode;
    TextInput pathSourceInput;
    TextInput pathDestInput;
    TextInput busIdInput;
    std::string pendingSource;

    // ---------------------------------------------------------------------
    // State machine - VisualizerState constants (replacing enum)
    // ---------------------------------------------------------------------
    static const int IDLE = 0;
    static const int SHOWING_PATH = 1;
    static const int TRACKING_BUS = 2;

    int state;

    // Active shortest path data (list of directed edges along the path)
    struct PathEdge {
        int from;
        int to;
    };
    PathEdge* activePathEdges;
    int activePathEdgesCount;
    int activePathEdgesCapacity;
    sf::Clock pathPulseClock;
    sf::Clock pathFadeInClock;  // For smooth fade-in transition
    float pathFadeInProgress;    // 0.0 to 1.0 for fade-in animation

    // Active bus tracking data
    struct BusVisual {
        Bus* bus;
        int* routeVertices; // Resolved graph vertex indices
        int routeVerticesCount;
        int routeVerticesCapacity;
        int currentSegment;             // Index into routeVertices
        float t;                        // 0..1 position along current segment
        float currentAngle;            // Current rotation angle for smooth interpolation
    };

    BusVisual* trackedBuses;  // Array of tracked buses
    int trackedBusesCount;
    int trackedBusesCapacity;
    bool showAllBuses;  // Flag to show all buses at once

    // Emergency routing visualization
    struct EmergencyRoute {
        int emergencyVertex;
        int hospitalVertex;
        int* pathVertices;
        int pathVerticesCount;
        int pathVerticesCapacity;
        int currentSegment;
        float t;
        float currentAngle;
        bool active;
        float pulseTime;  // For animation
        float glowIntensity;  // For glow effect
    };
    EmergencyRoute emergencyRoute;
    
    // Pulsing marker for nearest location visualization
    struct PulsingMarker {
        int vertexIndex = -1;
        float pulseTime = 0.0f;
        bool active = false;
        std::string label;
        double distance = 0.0;
    };
    PulsingMarker pulsingMarker;

    // Heatmap toggle
    bool heatmapEnabled;
    
    // Building connections toggle (default: off)
    bool showBuildingConnections;
    
    // Visualization states for live map visualizations
    bool trafficCongestionEnabled;
    bool resourceAllocationEnabled;
    bool routeEfficiencyEnabled;
    bool serviceCoverageEnabled;
    bool airportRailIntegrationEnabled;
    
    // Animation states for smooth transitions
    float overlayAlpha;           // 0.0 to 1.0 for fade in/out
    float overlayScale;           // 0.0 to 1.0 for scale animation
    float overlayAnimationTime;   // Time since overlay appeared
    bool overlayAnimating;
    float overlayContentZoom;      // 0.5 to 2.0 for content zoom (text, spacing, etc.)
    
    float heatmapAlpha;           // Fade animation for heatmap
    float trafficAlpha;           // Fade animation for traffic
    float resourceAlpha;          // Fade animation for resource allocation
    float routeAlpha;             // Fade animation for route efficiency
    float serviceAlpha;           // Fade animation for service coverage
    float airportAlpha;           // Fade animation for airport/rail
    
    float visualizationPulseTime; // Global pulse time for breathing effects
    float pathAnimationProgress;  // 0.0 to 1.0 for animated path drawing
    
    // Button hover states
    int hoveredButtonIndex;
    float buttonHoverAlpha[100];  // Hover alpha for each button (assuming max 100 buttons)
    
    // Visualization data storage
    struct TrafficEdge {
        int from;
        int to;
        float congestionLevel; // 0.0 to 1.0
    };
    TrafficEdge* trafficEdges;
    int trafficEdgesCount;
    int trafficEdgesCapacity;
    
    struct ResourceArea {
        string sectorName;
        float centerX;
        float centerY;
        float radius;
        int priority; // 1-5, higher = more urgent
        
        ResourceArea() : sectorName(""), centerX(0.0f), centerY(0.0f), radius(0.0f), priority(0) {}
    };
    ResourceArea* resourceAreas;
    int resourceAreasCount;
    int resourceAreasCapacity;
    
    struct RouteEfficiency {
        int from;
        int to;
        float efficiency; // 0.0 to 1.0
        bool isEfficient;
    };
    RouteEfficiency* routeEfficiencies;
    int routeEfficienciesCount;
    int routeEfficienciesCapacity;
    
    struct CoverageArea {
        string facilityType; // "hospital", "school", "facility"
        float centerX;
        float centerY;
        float coverageRadius;
        bool isCovered;
        
        CoverageArea() : facilityType(""), centerX(0.0f), centerY(0.0f), coverageRadius(0.0f), isCovered(false) {}
    };
    CoverageArea* coverageAreas;
    int coverageAreasCount;
    int coverageAreasCapacity;
    
    // Sector data structure for heatmap
    struct SectorData {
        float x = 0.0f;
        float y = 0.0f;
        int population = 0;
        
        SectorData() : x(0.0f), y(0.0f), population(0) {}
    };
    
    // Fullscreen state
    bool isFullscreen;
    sf::VideoMode windowedMode;
    
    // Sector population data for heatmap
    struct SectorPopulation {
        string sectorName;
        int population;
        float centerX;
        float centerY;
        
        SectorPopulation() : sectorName(""), population(0), centerX(0.0f), centerY(0.0f) {}
    };
    SectorPopulation* sectorPopulations;
    int sectorPopulationsCount;
    int sectorPopulationsCapacity;

    // ---------------------------------------------------------------------
    // Overlay panels (lists, search results, errors) - OverlayState constants (replacing enum)
    // ---------------------------------------------------------------------
    static const int OVERLAY_NONE = 0;
    static const int OVERLAY_TOP_SCHOOLS = 1;
    static const int OVERLAY_FACILITIES = 2;
    static const int OVERLAY_SEARCH_RESULT = 3;
    static const int OVERLAY_ERROR = 4;
    static const int OVERLAY_TREE_VIEWER = 5;  // For scrollable tree/hierarchy display
    static const int OVERLAY_INFO = 6;  // For informational overlays

    struct OverlayContent {
        string title;
        string* lines = nullptr;
        int linesCount = 0;
        int linesCapacity = 0;
        // Image support
        string* imagePaths = nullptr;  // Array of image paths for each item
        int imageCount = 0;
        int imageCapacity = 0;
        int displayType = 0;  // 0 = normal, 1 = ID card, 2 = school logos, 3 = medicine with image
    };

    int overlayState;
    OverlayContent overlayContent;
    sf::FloatRect overlayCloseBounds;
    sf::FloatRect overlayZoomInBounds;
    sf::FloatRect overlayZoomOutBounds;
    sf::FloatRect inputCloseButtonBounds; // Close button for input containers
    sf::FloatRect zoomInButtonBounds;     // Zoom in button bounds (default view)
    sf::FloatRect zoomOutButtonBounds;    // Zoom out button bounds (default view)
    sf::FloatRect fullscreenButtonBounds; // Fullscreen button bounds (default view)
    sf::FloatRect infoButtonBounds;       // Info button bounds (default view)
    float overlayScrollOffset;
    float overlayMaxScroll; // Maximum scroll offset for overlay content
    
    // Sidebar scrolling
    float sidebarScrollOffset;
    float sidebarMaxScroll;
    
public:
    /**
     * [FUNCTION PURPOSE]
     * Constructs CityRenderer with references to all city modules for graphical visualization.
     * Initializes SFML window, coordinate mapping, and all rendering resources.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Constant time initialization
     * Space Complexity: O(V) - Allocates coordinate arrays based on graph size
     * 
     * [PARAMETERS]
     * graph: Transport network graph for path visualization
     * buses: Hash table of bus data
     * edu: Education module for school visualization
     * med: Medical module for hospital visualization
     * comm: Commercial module for mall visualization
     * pub: Public facilities module
     * pop: Population module for heatmap data
     * 
     * [MEMORY MANAGEMENT]
     * Allocates nodeCoords array based on graph vertex count. All arrays are
     * deallocated in destructor. Uses manual memory management instead of STL vectors.
     */
    CityRenderer(Graph* graph,
                 HashTable* buses,
                 EducationModule* edu,
                 MedicalModule* med,
                 CommercialModule* comm,
                 PublicFacilitiesModule* pub,
                 PopulationModule* pop)
        : window(nullptr),
          sidebarWidthFraction(0.25f),
          sidebarCurrentOffset(0.0f),
          sidebarVisible(true),
          transportGraph(graph),
          busTable(buses),
          eduModule(edu),
          medModule(med),
          commModule(comm),
          pubModule(pub),
          popModule(pop),
          nodeCoords(nullptr),
          nodeCoordCount(0),
          roadMap(nullptr),
          mapWidth(0),
          mapHeight(0),
          mapOffsetX(0),
          mapOffsetY(0),
          stopGeos(nullptr),
          stopGeosCount(0),
          stopGeosCapacity(0),
          buttons(nullptr),
          buttonsCount(0),
          buttonsCapacity(0),
          buttonSections(nullptr),
          buttonSectionsCount(0),
          resultPanelOffset(0.f),
          resultPanelTargetOffset(0.f),
          activePathEdges(nullptr),
          activePathEdgesCount(0),
          activePathEdgesCapacity(0),
          grassLoaded(false),
          roadLoaded(false),
          houseLoaded(false),
          schoolLoaded(false),
          hospitalLoaded(false),
          mallLoaded(false),
          busLoaded(false),
          fontLoaded(false),
          propTreeLargeLoaded(false),
          propTreeMediumLoaded(false),
          propTreeSmallLoaded(false),
          propBushesLargeLoaded(false),
          propBushesMediumLoaded(false),
          propBushesSmallLoaded(false),
          propRock01Loaded(false),
          propRock02Loaded(false),
          propRock03Loaded(false),
          propRock04Loaded(false),
          propRock05Loaded(false),
          propCastleSquareLoaded(false),
          propCastleRoundLoaded(false),
          propWatchtowerShortLoaded(false),
          propWatchtowerTallLoaded(false),
          propWindmillLoaded(false),
          propHouseLoaded(false),
          propWellLoaded(false),
          propTentLoaded(false),
          propCampfireLoaded(false),
          propTreasureChestLoaded(false),
          propWoodenBarrelLoaded(false),
          propWoodenCartLoaded(false),
          propWoodenBridgeHLoaded(false),
          propWoodenBridgeVLoaded(false),
          propWoodenFenceHLoaded(false),
          propWoodenFenceVLoaded(false),
          propRedBannerLoaded(false),
          propBlueBannerLoaded(false),
          propFlagLoaded(false),
          propMagicStoneTowerLoaded(false),
          propTreeStumpShortLoaded(false),
          propTreeStumpTallLoaded(false),
          spritePIMSHospitalLoaded(false),
          spriteBeaconhouseLoaded(false),
          spriteCentaurusLoaded(false),
          spriteF6SuperMarketLoaded(false),
          spriteF7JinnahLoaded(false),
          spriteF8KechariLoaded(false),
          spriteF10ParkLoaded(false),
          spriteFaisalMosqueLoaded(false),
          spriteLakeViewParkLoaded(false),
          spriteG10MarkazLoaded(false),
          spriteG9AddaLoaded(false),
          spriteBlueAreaLoaded(false),
          spriteCityLoaded(false),
          spriteBackdropLoaded(false),
          spriteBenchLoaded(false),
          spriteLampLoaded(false),
          spriteTrashcanLoaded(false),
          spriteFlowersLoaded(false),
          spriteRocksLoaded(false),
          spriteRootsLoaded(false),
          spriteCatLoaded(false),
          spriteTreeLoaded(false),
          spriteStraightRoadLoaded(false),
          spriteLeftTurnRoadLoaded(false),
          spriteRightTurnRoadLoaded(false),
          spriteRoadIntersectionLoaded(false),
          spriteBusB101Loaded(false),
          spriteBusB102Loaded(false),
          spriteBusB201Loaded(false),
          spriteBusB305Loaded(false),
          spriteBusB402Loaded(false),
          state(IDLE),
          trackedBuses(nullptr),
          trackedBusesCount(0),
          trackedBusesCapacity(0),
          showAllBuses(false),
          inputMode(INPUT_NONE),
          heatmapEnabled(false),
          overlayState(OVERLAY_NONE),
          overlayScrollOffset(0.f),
          overlayMaxScroll(0.f),
          sidebarScrollOffset(0.f),
          sidebarMaxScroll(0.f),
          treeCount(0),
          treesCount(0),
          treesCapacity(0),
          trees(nullptr),
          showBuildingConnections(false),
          isFullscreen(false),
          trafficCongestionEnabled(false),
          resourceAllocationEnabled(false),
          routeEfficiencyEnabled(false),
          serviceCoverageEnabled(false),
          airportRailIntegrationEnabled(false),
          overlayAlpha(0.0f),
          overlayScale(0.0f),
          overlayAnimationTime(0.0f),
          overlayAnimating(false),
          overlayContentZoom(1.0f),
          heatmapAlpha(0.0f),
          trafficAlpha(0.0f),
          resourceAlpha(0.0f),
          routeAlpha(0.0f),
          serviceAlpha(0.0f),
          airportAlpha(0.0f),
          visualizationPulseTime(0.0f),
          pathAnimationProgress(0.0f),
          pathFadeInProgress(0.0f),
          hoveredButtonIndex(-1),
          buttonHoverAlpha{0.0f},  // Initialize all to 0
          trafficEdges(nullptr),
          trafficEdgesCount(0),
          trafficEdgesCapacity(0),
          resourceAreas(nullptr),
          resourceAreasCount(0),
          resourceAreasCapacity(0),
          routeEfficiencies(nullptr),
          routeEfficienciesCount(0),
          routeEfficienciesCapacity(0),
          coverageAreas(nullptr),
          coverageAreasCount(0),
          coverageAreasCapacity(0) {
        // Initialize tree loaded flags
        for (int i = 0; i < 27; i++) {
            treeLoaded[i] = false;
        }
        // Initialize ground tiles loaded flags
        for (int i = 0; i < 56; i++) {
            groundTilesLoaded[i] = false;
        }
        // Initialize tracked buses array
        trackedBusesCapacity = 10;
        trackedBuses = new BusVisual[trackedBusesCapacity];
        for (int i = 0; i < trackedBusesCapacity; i++) {
            trackedBuses[i].bus = nullptr;
            trackedBuses[i].routeVertices = nullptr;
            trackedBuses[i].routeVerticesCount = 0;
            trackedBuses[i].routeVerticesCapacity = 0;
            trackedBuses[i].currentSegment = 0;
            trackedBuses[i].t = 0.0f;
            trackedBuses[i].currentAngle = 0.0f;
        }
        
        // Initialize emergency route
        emergencyRoute.emergencyVertex = -1;
        emergencyRoute.hospitalVertex = -1;
        emergencyRoute.pathVertices = nullptr;
        emergencyRoute.pathVerticesCount = 0;
        emergencyRoute.pathVerticesCapacity = 0;
        emergencyRoute.currentSegment = 0;
        emergencyRoute.t = 0.0f;
        emergencyRoute.currentAngle = 0.0f;
        emergencyRoute.active = false;
        emergencyRoute.pulseTime = 0.0f;
        emergencyRoute.glowIntensity = 1.0f;
        
        // Initialize sector populations
        sectorPopulations = nullptr;
        sectorPopulationsCount = 0;
        sectorPopulationsCapacity = 0;
        
        // Initialize trees array
        trees = nullptr;
        treesCount = 0;
        treesCapacity = 0;
        
        // Initialize flags
        showBuildingConnections = false;
        isFullscreen = false;
        
        // Initialize pulsing marker
        pulsingMarker.vertexIndex = -1;
        pulsingMarker.pulseTime = 0.f;
        pulsingMarker.active = false;
        pulsingMarker.label = "";
        pulsingMarker.distance = 0.0;
        
        // Initialize OverlayContent arrays
        overlayContent.title = "";
        overlayContent.lines = nullptr;
        overlayContent.linesCount = 0;
        overlayContent.linesCapacity = 0;
        // Allocate coordinate array for graph vertices - manual memory management
        int n = (transportGraph ? transportGraph->getNumVertices() : 0);
        nodeCoordCount = n;
        if (n > 0) {
            nodeCoords = new NodeCoord[n];
            for (int i = 0; i < n; i++) {
                nodeCoords[i].x = 0.0f;
                nodeCoords[i].y = 0.0f;
                nodeCoords[i].hasCoord = false;
            }
        } else {
            nodeCoords = nullptr;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates all dynamically allocated arrays and SFML resources.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N) - Must traverse arrays to clean up nested allocations
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Manually deletes all arrays allocated with new[]:
     * - nodeCoords: Graph vertex coordinates
     * - stopGeos: Geographic stop data
     * - buttons: UI button array
     * - activePathEdges: Path visualization edges
     * - trackedBuses: Bus visualization data (with nested routeVertices arrays)
     * - overlayContent.lines: Overlay text lines
     * - emergencyRoute.pathVertices: Emergency route path
     * - sectorPopulations: Heatmap data
     * - trees: Tree placement data
     * - roadMap: Tile-based road grid
     * Each nested array (routeVertices) is deleted before parent array.
     */
    ~CityRenderer() {
        if (window) {
            delete window;
            window = nullptr;
        }
        if (nodeCoords) {
            delete[] nodeCoords;
            nodeCoords = nullptr;
        }
        if (stopGeos) {
            delete[] stopGeos;
            stopGeos = nullptr;
        }
        if (buttons) {
            delete[] buttons;
            buttons = nullptr;
        }
        if (activePathEdges) {
            delete[] activePathEdges;
            activePathEdges = nullptr;
        }
        if (trackedBuses) {
            for (int i = 0; i < trackedBusesCount; i++) {
                if (trackedBuses[i].routeVertices) {
                    delete[] trackedBuses[i].routeVertices;
                    trackedBuses[i].routeVertices = nullptr;
                }
            }
            delete[] trackedBuses;
            trackedBuses = nullptr;
        }
        if (overlayContent.lines) {
            for (int i = 0; i < overlayContent.linesCount; i++) {
                overlayContent.lines[i].clear();
            }
            delete[] overlayContent.lines;
            overlayContent.lines = nullptr;
        }
        if (emergencyRoute.pathVertices) {
            delete[] emergencyRoute.pathVertices;
            emergencyRoute.pathVertices = nullptr;
        }
        if (sectorPopulations) {
            delete[] sectorPopulations;
            sectorPopulations = nullptr;
        }
        if (trees) {
            delete[] trees;
            trees = nullptr;
        }
        if (roadMap) {
            delete[] roadMap;
            roadMap = nullptr;
        }
    }

    // ---------------------------------------------------------------------
    // Dynamic array helper functions - Manual memory management
    // ---------------------------------------------------------------------
    
    /**
     * [FUNCTION PURPOSE]
     * Expands stopGeos array by doubling capacity when full.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must copy all existing elements
     * Space Complexity: O(n) - Allocates new array of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new array, copies existing elements, then deletes old array.
     * Prevents array overflow during CSV coordinate loading.
     */
    void expandStopGeosArray() {
        int newCapacity = (stopGeosCapacity == 0) ? 100 : stopGeosCapacity * 2;
        StopGeo* newArray = new StopGeo[newCapacity];
        if (!newArray) return;
        if (stopGeos && stopGeosCount > 0) {
            int copyCount = (stopGeosCount < newCapacity) ? stopGeosCount : newCapacity;
            for (int i = 0; i < copyCount; i++) {
                newArray[i] = stopGeos[i];
            }
            delete[] stopGeos;
        }
        stopGeos = newArray;
        stopGeosCapacity = newCapacity;
    }

    /**
     * [FUNCTION PURPOSE]
     * Expands buttons array by doubling capacity when full.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must copy all existing elements
     * Space Complexity: O(n) - Allocates new array of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new array, copies existing buttons, then deletes old array.
     */
    void expandButtonsArray() {
        int newCapacity = (buttonsCapacity == 0) ? 20 : buttonsCapacity * 2;
        Button* newArray = new Button[newCapacity];
        if (!newArray) return;
        if (buttons && buttonsCount > 0) {
            int copyCount = (buttonsCount < newCapacity) ? buttonsCount : newCapacity;
            for (int i = 0; i < copyCount; i++) {
                newArray[i] = buttons[i];
            }
            delete[] buttons;
        }
        buttons = newArray;
        buttonsCapacity = newCapacity;
    }

    /**
     * [FUNCTION PURPOSE]
     * Expands activePathEdges array by doubling capacity when full.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must copy all existing elements
     * Space Complexity: O(n) - Allocates new array of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new array, copies existing path edges, then deletes old array.
     * Used for storing shortest path visualization data.
     */
    void expandPathEdgesArray() {
        int newCapacity = (activePathEdgesCapacity == 0) ? 50 : activePathEdgesCapacity * 2;
        PathEdge* newArray = new PathEdge[newCapacity];
        if (!newArray) return;
        if (activePathEdges && activePathEdgesCount > 0) {
            int copyCount = (activePathEdgesCount < newCapacity) ? activePathEdgesCount : newCapacity;
            for (int i = 0; i < copyCount; i++) {
                newArray[i] = activePathEdges[i];
            }
            delete[] activePathEdges;
        }
        activePathEdges = newArray;
        activePathEdgesCapacity = newCapacity;
    }

    /**
     * [FUNCTION PURPOSE]
     * Expands routeVertices array for a specific bus visual by doubling capacity.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must copy all existing vertices
     * Space Complexity: O(n) - Allocates new array of double size
     * 
     * [PARAMETERS]
     * busVisual: Reference to BusVisual structure whose routeVertices array to expand
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new array, copies existing route vertices, then deletes old array.
     * Used when bus route has more stops than initially allocated.
     */
    void expandRouteVerticesArray(BusVisual& busVisual) {
        int newCapacity = (busVisual.routeVerticesCapacity == 0) ? 50 : busVisual.routeVerticesCapacity * 2;
        int* newArray = new int[newCapacity];
        if (!newArray) return;
        if (busVisual.routeVertices && busVisual.routeVerticesCount > 0) {
            int copyCount = (busVisual.routeVerticesCount < newCapacity) ? busVisual.routeVerticesCount : newCapacity;
            for (int i = 0; i < copyCount; i++) {
                newArray[i] = busVisual.routeVertices[i];
            }
            delete[] busVisual.routeVertices;
        }
        busVisual.routeVertices = newArray;
        busVisual.routeVerticesCapacity = newCapacity;
    }

    /**
     * [FUNCTION PURPOSE]
     * Expands trackedBuses array by doubling capacity when full.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must copy all existing buses
     * Space Complexity: O(n) - Allocates new array of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new array, initializes all slots, copies existing buses, then deletes old array.
     * Note: routeVertices arrays within BusVisual are not copied (shallow copy),
     * they remain owned by original BusVisual structures.
     */
    void expandTrackedBusesArray() {
        int newCapacity = (trackedBusesCapacity == 0) ? 10 : trackedBusesCapacity * 2;
        BusVisual* newArray = new BusVisual[newCapacity];
        if (!newArray) return;
        
        for (int i = 0; i < newCapacity; i++) {
            newArray[i].bus = nullptr;
            newArray[i].routeVertices = nullptr;
            newArray[i].routeVerticesCount = 0;
            newArray[i].routeVerticesCapacity = 0;
            newArray[i].currentSegment = 0;
            newArray[i].t = 0.0f;
            newArray[i].currentAngle = 0.0f;
        }
        
        if (trackedBuses && trackedBusesCount > 0) {
            int copyCount = (trackedBusesCount < newCapacity) ? trackedBusesCount : newCapacity;
            for (int i = 0; i < copyCount; i++) {
                newArray[i] = trackedBuses[i];
            }
        }
        
        delete[] trackedBuses;
        trackedBuses = newArray;
        trackedBusesCapacity = newCapacity;
    }

    /**
     * [FUNCTION PURPOSE]
     * Searches for a tracked bus by ID in the trackedBuses array.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Linear search through tracked buses
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [PARAMETERS]
     * busId: Bus identifier to search for (case-insensitive)
     * 
     * [RETURNS]
     * Index of bus in trackedBuses array if found, -1 otherwise
     */
    int findTrackedBusIndex(const std::string& busId) {
        std::string key = Utils::toUpper(Utils::trim(busId));
        for (int i = 0; i < trackedBusesCount; i++) {
            if (trackedBuses[i].bus && Utils::toUpper(trackedBuses[i].bus->busNo) == key) {
                return i;
            }
        }
        return -1;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Converts diagonal path segments into orthogonal L-shaped waypoints for bus movement.
     * Ensures buses move only horizontally or vertically, never diagonally, for realistic
     * road-based navigation.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V) - Searches through all vertices to find corner waypoint
     * Space Complexity: O(1) - Only modifies existing routeVertices array
     * 
     * [PARAMETERS]
     * busVisual: Reference to BusVisual structure to modify route
     * fromVertex: Source vertex index in graph
     * toVertex: Destination vertex index in graph
     * 
     * [ALGORITHM LOGIC]
     * If path is already orthogonal (same row/column), adds destination directly.
     * Otherwise, finds closest existing vertex at L-corner (tileX2, tileY1) and
     * inserts it as intermediate waypoint. Expands routeVertices array if needed.
     * 
     * [MEMORY MANAGEMENT]
     * May call expandRouteVerticesArray() which allocates new array and deletes old one.
     * All memory is managed within BusVisual structure.
     */
    void addOrthogonalPathSegment(BusVisual& busVisual, int fromVertex, int toVertex) {
        if (!nodeCoords || fromVertex < 0 || fromVertex >= nodeCoordCount ||
            toVertex < 0 || toVertex >= nodeCoordCount ||
            !nodeCoords[fromVertex].hasCoord || !nodeCoords[toVertex].hasCoord) {
            // Invalid coordinates: add destination directly without waypoint processing
            if (busVisual.routeVerticesCount >= busVisual.routeVerticesCapacity) {
                expandRouteVerticesArray(busVisual);
            }
            if (busVisual.routeVerticesCount < busVisual.routeVerticesCapacity) {
                busVisual.routeVertices[busVisual.routeVerticesCount] = toVertex;
                busVisual.routeVerticesCount++;
            }
            return;
        }
        
        float x1 = nodeCoords[fromVertex].x;
        float y1 = nodeCoords[fromVertex].y;
        float x2 = nodeCoords[toVertex].x;
        float y2 = nodeCoords[toVertex].y;
        
        // Convert world coordinates to tile grid for orthogonal path calculation
        int tileX1 = worldToTileX(x1);
        int tileY1 = worldToTileY(y1);
        int tileX2 = worldToTileX(x2);
        int tileY2 = worldToTileY(y2);
        
        // Calculate tile grid differences to determine if path is diagonal
        int dx = tileX2 - tileX1;
        int dy = tileY2 - tileY1;
        
        // Path is already orthogonal (horizontal or vertical): add destination directly
        if (dx == 0 || dy == 0) {
            // Prevent duplicate vertices in route (check last added vertex)
            if (busVisual.routeVerticesCount > 0 && 
                busVisual.routeVertices[busVisual.routeVerticesCount - 1] == toVertex) {
                return;
            }
            if (busVisual.routeVerticesCount >= busVisual.routeVerticesCapacity) {
                expandRouteVerticesArray(busVisual);
            }
            if (busVisual.routeVerticesCount < busVisual.routeVerticesCapacity) {
                busVisual.routeVertices[busVisual.routeVerticesCount] = toVertex;
                busVisual.routeVerticesCount++;
            }
            return;
        }
        
        // Diagonal path requires L-shape: find intermediate corner waypoint
        // Corner point is at (tileX2, tileY1) - horizontal then vertical movement
        float cornerX = tileToWorldX(tileX2);
        float cornerY = tileToWorldY(tileY1);
        
        // Search for closest existing graph vertex near corner point
        // This ensures waypoint uses actual road network vertex, not arbitrary position
        int closestCornerVertex = -1;
        float minCornerDist = 999999.0f;
        int n = transportGraph->getNumVertices();
        
        for (int i = 0; i < n && i < nodeCoordCount; i++) {
            if (!nodeCoords[i].hasCoord) continue;
            float vx = nodeCoords[i].x;
            float vy = nodeCoords[i].y;
            float dist = std::sqrt((vx - cornerX) * (vx - cornerX) + (vy - cornerY) * (vy - cornerY));
            
            // Vertex must be within 2 tiles of corner and lie on L-path (same row or column)
            if (dist < minCornerDist && dist < TILE_SIZE * 2.0f) {
                int vTileX = worldToTileX(vx);
                int vTileY = worldToTileY(vy);
                // Verify vertex is on L-path: same row as start OR same column as end
                if ((vTileY == tileY1 && ((vTileX >= tileX1 && vTileX <= tileX2) || (vTileX <= tileX1 && vTileX >= tileX2))) ||
                    (vTileX == tileX2 && ((vTileY >= tileY1 && vTileY <= tileY2) || (vTileY <= tileY1 && vTileY >= tileY2)))) {
                    minCornerDist = dist;
                    closestCornerVertex = i;
                }
            }
        }
        
        // Insert corner vertex as intermediate waypoint if valid vertex found
        if (closestCornerVertex != -1 && closestCornerVertex != fromVertex && closestCornerVertex != toVertex) {
            if (busVisual.routeVerticesCount >= busVisual.routeVerticesCapacity) {
                expandRouteVerticesArray(busVisual);
            }
            if (busVisual.routeVerticesCount < busVisual.routeVerticesCapacity) {
                busVisual.routeVertices[busVisual.routeVerticesCount] = closestCornerVertex;
                busVisual.routeVerticesCount++;
            }
        }
        
        // Add destination vertex, avoiding duplicates
        if (busVisual.routeVerticesCount > 0 && 
            busVisual.routeVertices[busVisual.routeVerticesCount - 1] == toVertex) {
            return;
        }
        if (busVisual.routeVerticesCount >= busVisual.routeVerticesCapacity) {
            expandRouteVerticesArray(busVisual);
        }
        if (busVisual.routeVerticesCount < busVisual.routeVerticesCapacity) {
            busVisual.routeVertices[busVisual.routeVerticesCount] = toVertex;
            busVisual.routeVerticesCount++;
        }
    }

    /**
     * [FUNCTION PURPOSE]
     * Expands overlay text lines array by doubling capacity when full.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must copy all existing string elements
     * Space Complexity: O(n) - Allocates new array of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new string array, copies existing lines using string copy constructor,
     * then deletes old array. String objects handle their own internal memory.
     */
    void expandOverlayLinesArray() {
        int newCapacity = (overlayContent.linesCapacity == 0) ? 50 : overlayContent.linesCapacity * 2;
        string* newArray = new string[newCapacity];
        if (!newArray) return;
        if (overlayContent.lines && overlayContent.linesCount > 0) {
            int copyCount = (overlayContent.linesCount < newCapacity) ? overlayContent.linesCount : newCapacity;
            for (int i = 0; i < copyCount; i++) {
                newArray[i] = overlayContent.lines[i];
            }
            delete[] overlayContent.lines;
        }
        overlayContent.lines = newArray;
        overlayContent.linesCapacity = newCapacity;
    }

    /**
     * [FUNCTION PURPOSE]
     * Clears and deallocates all overlay text lines and image paths arrays.
     * Resets overlay content to empty state, freeing all dynamically allocated memory.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must clear all string objects before deletion
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Manually deletes overlayContent.lines array after clearing all string objects.
     * Also deletes overlayContent.imagePaths array. Resets all counts and capacities to 0.
     */
    void clearOverlayLines() {
        if (overlayContent.lines) {
            for (int i = 0; i < overlayContent.linesCount; i++) {
                overlayContent.lines[i].clear();
            }
            delete[] overlayContent.lines;
            overlayContent.lines = nullptr;
        }
        overlayContent.linesCount = 0;
        overlayContent.linesCapacity = 0;
        
        // Deallocate image paths array
        if (overlayContent.imagePaths) {
            delete[] overlayContent.imagePaths;
            overlayContent.imagePaths = nullptr;
        }
        overlayContent.imageCount = 0;
        overlayContent.imageCapacity = 0;
        overlayContent.displayType = 0;
    }

    // ---------------------------------------------------------------------
    // PUBLIC ENTRY POINT
    // ---------------------------------------------------------------------
    
    /**
     * [FUNCTION PURPOSE]
     * Main render loop that initializes SFML window and runs the graphical dashboard.
     * Handles event processing, state updates, and rendering at 60 FPS.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) per frame - Main loop runs indefinitely until window closes
     * Space Complexity: O(V + E) - Stores graph visualization data
     * 
     * [ALGORITHM LOGIC]
     * Standard game loop: handleEvents() -> update(dt) -> render().
     * Coordinate mapping converts graph vertices to 2D screen coordinates.
     * Road grid uses tile-based autotiling for efficient rendering.
     */
    void run() {
        windowedMode = sf::VideoMode(1280, 720);
        
        window = new sf::RenderWindow(
            windowedMode,
            "Smart City Dashboard - Islamabad",
            sf::Style::Close | sf::Style::Resize
        );
        window->setFramerateLimit(60);
        
        mapView.reset(sf::FloatRect(0.f, 0.f, 2000.f, 2000.f));

        loadAssets();
        buildSidebarButtons();

        sf::Vector2u winSize = window->getSize();
        float sidebarWidth = winSize.x * sidebarWidthFraction;
        float inputAreaX = sidebarWidth + 20.f;
        float inputAreaWidth = winSize.x - inputAreaX - 20.f;
        sf::Vector2f boxSize(inputAreaWidth, 28.f);
        sf::Vector2f boxPos1(inputAreaX, 80.f);
        sf::Vector2f boxPos2(inputAreaX, 120.f);
        pathSourceInput.init(&uiFont, boxPos1, boxSize);
        pathDestInput.init(&uiFont, boxPos2, boxSize);
        busIdInput.init(&uiFont, boxPos1, boxSize);

        buildCoordinateMappingFromStopsCSV();
        ensureFallbackCoords();
        ensureAllStopsConnected();
        addSpecificConnections();
        enforceMinimumDistance();
        buildRoadGrid();
        buildSectorPopulationData();
        
        trees = nullptr;
        treesCount = 0;
        treesCapacity = 0;
        generateTreePlacements();

        frameClock.restart();
        
        while (window->isOpen()) {
            float dt = frameClock.restart().asSeconds();
            handleEvents();
            update(dt);
            render();
        }
    }
    
private:
    // ---------------------------------------------------------------------
    // Asset loading with fallbacks
    // ---------------------------------------------------------------------
    
    /**
     * [FUNCTION PURPOSE]
     * Helper function to load texture from file and set success flag.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - File I/O operation
     * Space Complexity: O(1) - Only sets flag
     * 
     * [PARAMETERS]
     * path: File path to texture
     * tex: SFML texture reference to load into
     * flag: Boolean reference to set on success/failure
     */
    void loadTextureWithFlag(const string& path, sf::Texture& tex, bool& flag) {
        if (tex.loadFromFile(path)) {
            flag = true;
        } else {
            //cerr << "Warning: Failed to load texture: " << path << endl;
            flag = false;
        }
    }

    /**
     * [FUNCTION PURPOSE]
     * Loads all graphical assets (textures, fonts) required for rendering.
     * Includes terrain tiles, buildings, vehicles, props, and UI elements.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Fixed number of assets to load
     * Space Complexity: O(1) - Textures stored in member variables
     * 
     * [MEMORY MANAGEMENT]
     * SFML textures manage their own memory. Textures are stored as member variables
     * and automatically cleaned up when CityRenderer is destroyed.
     */
    void loadAssets() {
        const string base = "assets/";
        const string pngBase = base + "PNG/";

        loadTextureWithFlag(base + "tiles/grass.png", grassTexture, grassLoaded);
        if (grassLoaded) {
            grassTexture.setRepeated(true);
        }
        for (int i = 0; i < 56; i++) {
            std::ostringstream oss;
            oss << pngBase << "ground_" << std::setfill('0') << std::setw(2) << (i + 1) << ".png";
            loadTextureWithFlag(oss.str(), groundTiles[i], groundTilesLoaded[i]);
        }

        loadTextureWithFlag(base + "buildings/house.png", houseTexture, houseLoaded);
        loadTextureWithFlag(base + "buildings/school.png", schoolTexture, schoolLoaded);
        loadTextureWithFlag(base + "buildings/hospital.png", hospitalTexture, hospitalLoaded);
        loadTextureWithFlag(base + "buildings/mall.png", mallTexture, mallLoaded);

        loadTextureWithFlag(base + "vehicles/bus.png", busTexture, busLoaded);

        for (int i = 0; i < 27; i++) {
            std::ostringstream oss;
            oss << base << "trees/" << std::setfill('0') << std::setw(2) << (i + 1) << ".png";
            loadTextureWithFlag(oss.str(), treeTextures[i], treeLoaded[i]);
        }

        loadTextureWithFlag(pngBase + "prop_tree_large.png", propTreeLarge, propTreeLargeLoaded);
        loadTextureWithFlag(pngBase + "prop_tree_medium.png", propTreeMedium, propTreeMediumLoaded);
        loadTextureWithFlag(pngBase + "prop_tree_small.png", propTreeSmall, propTreeSmallLoaded);
        
        loadTextureWithFlag(pngBase + "prop_bushes_large.png", propBushesLarge, propBushesLargeLoaded);
        loadTextureWithFlag(pngBase + "prop_bushes_medium.png", propBushesMedium, propBushesMediumLoaded);
        loadTextureWithFlag(pngBase + "prop_bushes_small.png", propBushesSmall, propBushesSmallLoaded);
        
        loadTextureWithFlag(pngBase + "prop_rock_01.png", propRock01, propRock01Loaded);
        loadTextureWithFlag(pngBase + "prop_rock_02.png", propRock02, propRock02Loaded);
        loadTextureWithFlag(pngBase + "prop_rock_03.png", propRock03, propRock03Loaded);
        loadTextureWithFlag(pngBase + "prop_rock_04.png", propRock04, propRock04Loaded);
        loadTextureWithFlag(pngBase + "prop_rock_05.png", propRock05, propRock05Loaded);
        
        loadTextureWithFlag(pngBase + "prop_castle_square.png", propCastleSquare, propCastleSquareLoaded);
        loadTextureWithFlag(pngBase + "prop_castle_round.png", propCastleRound, propCastleRoundLoaded);
        
        loadTextureWithFlag(pngBase + "prop_watchtower_short.png", propWatchtowerShort, propWatchtowerShortLoaded);
        loadTextureWithFlag(pngBase + "prop_watchtower_tall.png", propWatchtowerTall, propWatchtowerTallLoaded);
        
        loadTextureWithFlag(pngBase + "prop_windmill.png", propWindmill, propWindmillLoaded);
        loadTextureWithFlag(pngBase + "prop_house.png", propHouse, propHouseLoaded);
        loadTextureWithFlag(pngBase + "prop_well.png", propWell, propWellLoaded);
        
        loadTextureWithFlag(pngBase + "prop_tent.png", propTent, propTentLoaded);
        loadTextureWithFlag(pngBase + "prop_campfire.png", propCampfire, propCampfireLoaded);
        
        loadTextureWithFlag(pngBase + "prop_treasure_chest.png", propTreasureChest, propTreasureChestLoaded);
        loadTextureWithFlag(pngBase + "prop_wooden_barrel.png", propWoodenBarrel, propWoodenBarrelLoaded);
        loadTextureWithFlag(pngBase + "prop_wooden_cart.png", propWoodenCart, propWoodenCartLoaded);
        
        loadTextureWithFlag(pngBase + "prop_wooden_bridge_horizontal.png", propWoodenBridgeH, propWoodenBridgeHLoaded);
        loadTextureWithFlag(pngBase + "prop_wooden_bridge_vertical.png", propWoodenBridgeV, propWoodenBridgeVLoaded);
        
        loadTextureWithFlag(pngBase + "prop_wooden_fence_horizontal.png", propWoodenFenceH, propWoodenFenceHLoaded);
        loadTextureWithFlag(pngBase + "prop_wooden_fence_vertical.png", propWoodenFenceV, propWoodenFenceVLoaded);
        
        loadTextureWithFlag(pngBase + "prop_red_banner.png", propRedBanner, propRedBannerLoaded);
        loadTextureWithFlag(pngBase + "prop_blue_banner.png", propBlueBanner, propBlueBannerLoaded);
        loadTextureWithFlag(pngBase + "prop_flag.png", propFlag, propFlagLoaded);
        
        loadTextureWithFlag(pngBase + "prop_magic_stone_tower.png", propMagicStoneTower, propMagicStoneTowerLoaded);
        
        loadTextureWithFlag(pngBase + "prop_tree_stump_short.png", propTreeStumpShort, propTreeStumpShortLoaded);
        loadTextureWithFlag(pngBase + "prop_tree_stump_tall.png", propTreeStumpTall, propTreeStumpTallLoaded);

        const string spritesBase = base + "sprites/";
        loadTextureWithFlag(spritesBase + "PIMS Hospital.png", spritePIMSHospital, spritePIMSHospitalLoaded);
        loadTextureWithFlag(spritesBase + "Beaconhouse.png", spriteBeaconhouse, spriteBeaconhouseLoaded);
        loadTextureWithFlag(spritesBase + "Centaurus.png", spriteCentaurus, spriteCentaurusLoaded);
        loadTextureWithFlag(spritesBase + "F-6 Super Market.png", spriteF6SuperMarket, spriteF6SuperMarketLoaded);
        loadTextureWithFlag(spritesBase + "F-7 Jinnah.png", spriteF7Jinnah, spriteF7JinnahLoaded);
        loadTextureWithFlag(spritesBase + "F-8 Kechari.png", spriteF8Kechari, spriteF8KechariLoaded);
        loadTextureWithFlag(spritesBase + "F-10 Park.png", spriteF10Park, spriteF10ParkLoaded);
        loadTextureWithFlag(spritesBase + "Faisal Mosque.png", spriteFaisalMosque, spriteFaisalMosqueLoaded);
        loadTextureWithFlag(spritesBase + "Lake View Park.png", spriteLakeViewPark, spriteLakeViewParkLoaded);
        loadTextureWithFlag(spritesBase + "G-10 Markaz.png", spriteG10Markaz, spriteG10MarkazLoaded);
        loadTextureWithFlag(spritesBase + "G-9 Adda.png", spriteG9Adda, spriteG9AddaLoaded);
        loadTextureWithFlag(spritesBase + "Blue Area.png", spriteBlueArea, spriteBlueAreaLoaded);
        loadTextureWithFlag(spritesBase + "City.png", spriteCity, spriteCityLoaded);
        loadTextureWithFlag(spritesBase + "Backdrop.png", spriteBackdrop, spriteBackdropLoaded);
        
        loadTextureWithFlag(spritesBase + "Bench.png", spriteBench, spriteBenchLoaded);
        loadTextureWithFlag(spritesBase + "Lamp.png", spriteLamp, spriteLampLoaded);
        loadTextureWithFlag(spritesBase + "Trashcan.png", spriteTrashcan, spriteTrashcanLoaded);
        loadTextureWithFlag(spritesBase + "Flowers.png", spriteFlowers, spriteFlowersLoaded);
        loadTextureWithFlag(spritesBase + "Rocks.png", spriteRocks, spriteRocksLoaded);
        loadTextureWithFlag(spritesBase + "Roots.png", spriteRoots, spriteRootsLoaded);
        loadTextureWithFlag(spritesBase + "Cat.png", spriteCat, spriteCatLoaded);
        loadTextureWithFlag(spritesBase + "Tree.png", spriteTree, spriteTreeLoaded);
        
        loadTextureWithFlag(spritesBase + "Straight Road.png", spriteStraightRoad, spriteStraightRoadLoaded);
        loadTextureWithFlag(spritesBase + "Left Turn Road.png", spriteLeftTurnRoad, spriteLeftTurnRoadLoaded);
        loadTextureWithFlag(spritesBase + "Right Turn Road.png", spriteRightTurnRoad, spriteRightTurnRoadLoaded);
        loadTextureWithFlag(spritesBase + "Road Intersection.png", spriteRoadIntersection, spriteRoadIntersectionLoaded);
        
        loadTextureWithFlag(spritesBase + "B101.png", spriteBusB101, spriteBusB101Loaded);
        loadTextureWithFlag(spritesBase + "B102.png", spriteBusB102, spriteBusB102Loaded);
        loadTextureWithFlag(spritesBase + "B201.png", spriteBusB201, spriteBusB201Loaded);
        loadTextureWithFlag(spritesBase + "B305.png", spriteBusB305, spriteBusB305Loaded);
        loadTextureWithFlag(spritesBase + "B402.png", spriteBusB402, spriteBusB402Loaded);
        
        if (uiFont.loadFromFile(spritesBase + "font/PixelOperator.ttf")) {
            fontLoaded = true;
            const_cast<sf::Texture&>(uiFont.getTexture(24)).setSmooth(false);
            const_cast<sf::Texture&>(uiFont.getTexture(20)).setSmooth(false);
            const_cast<sf::Texture&>(uiFont.getTexture(22)).setSmooth(false);
            const_cast<sf::Texture&>(uiFont.getTexture(28)).setSmooth(false);
        } else {
            cerr << "Warning: Failed to load UI font. Text will not render correctly." << endl;
            fontLoaded = false;
        }

        configureSpriteOrFallback(grassTexture, grassLoaded, grassSprite, grassFallback, sf::Vector2f(64.f, 64.f), sf::Color(60, 120, 60));
        configureSpriteOrFallback(houseTexture, houseLoaded, houseSprite, houseFallback, sf::Vector2f(48.f, 48.f), sf::Color(200, 200, 200));
        configureSpriteOrFallback(schoolTexture, schoolLoaded, schoolSprite, schoolFallback, sf::Vector2f(48.f, 48.f), sf::Color(240, 240, 80));
        configureSpriteOrFallback(hospitalTexture, hospitalLoaded, hospitalSprite, hospitalFallback, sf::Vector2f(48.f, 48.f), sf::Color(220, 60, 60));
        configureSpriteOrFallback(mallTexture, mallLoaded, mallSprite, mallFallback, sf::Vector2f(48.f, 48.f), sf::Color(80, 120, 200));
        configureSpriteOrFallback(busTexture, busLoaded, busSprite, busFallback, sf::Vector2f(40.f, 24.f), sf::Color(255, 200, 0));

        busSprite.setOrigin(busSprite.getLocalBounds().width / 2.f,
                            busSprite.getLocalBounds().height / 2.f);
        busFallback.setOrigin(busFallback.getSize().x / 2.f,
                              busFallback.getSize().y / 2.f);
    }

    /**
     * [FUNCTION PURPOSE]
     * Configures sprite with texture if loaded, otherwise sets up fallback rectangle shape.
     * Ensures visual representation even when texture files are missing.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple assignment operations
     * Space Complexity: O(1) - Only modifies existing objects
     * 
     * [PARAMETERS]
     * tex: SFML texture reference (may be unloaded)
     * loaded: Boolean flag indicating if texture loaded successfully
     * sprite: SFML sprite reference to configure
     * fallback: Rectangle shape to use as fallback if texture not loaded
     * size: Size for fallback rectangle
     * color: Color for fallback rectangle
     */
    void configureSpriteOrFallback(sf::Texture& tex,
                                   bool loaded,
                                   sf::Sprite& sprite,
                                   sf::RectangleShape& fallback,
                                   const sf::Vector2f& size,
                                   const sf::Color& color) {
        if (loaded) {
            sprite.setTexture(tex);
        }
        fallback.setSize(size);
        fallback.setFillColor(color);
        fallback.setOrigin(size.x / 2.f, size.y / 2.f);
    }

    // ---------------------------------------------------------------------
    // Coordinate mapping from stops.csv lat/long -> 0..2000 world
    // ---------------------------------------------------------------------
    
    /**
     * [FUNCTION PURPOSE]
     * Builds coordinate mapping from CSV latitude/longitude to 2D world coordinates.
     * Reads stops.csv, parses coordinates, and arranges stops in a grid layout.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N^2) - Bubble sort for stop ordering
     * Space Complexity: O(N) - Stores all stop geographic data
     * 
     * [ALGORITHM LOGIC]
     * Two-pass approach: first reads all stops and finds min/max lat/lon bounds,
     * then sorts stops by latitude (rows) and longitude (columns) to create
     * a 3-stops-per-row grid layout. Falls back to grid layout if CSV unavailable.
     * 
     * [MEMORY MANAGEMENT]
     * Uses expandStopGeosArray() for dynamic array growth. Allocates StopGeo
     * structures on heap to store coordinate data.
     */
    void buildCoordinateMappingFromStopsCSV() {
        if (!transportGraph) return;

        stopGeosCount = 0;

        std::ifstream file("SmartCity_dataset/stops.csv");
        if (!file.is_open()) {
            cerr << "Warning: Could not open stops.csv for coordinate mapping. Falling back to grid layout." << endl;
            gridAssignCoords();
            return;
        }

        string line;
        if (!std::getline(file, line)) {
            cerr << "Warning: stops.csv empty. Falling back to grid layout." << endl;
            file.close();
            gridAssignCoords();
            return;
        }
        double minLat =  1e9;
        double maxLat = -1e9;
        double minLon =  1e9;
        double maxLon = -1e9;

        while (std::getline(file, line)) {
            if (line.length() == 0) continue;

            string fields[3];
            int parsed = Utils::parseCSVLine(line, fields, 3);
            if (parsed < 3) continue;

            string name = fields[1];
            string coordStr = fields[2];
            if (name.length() == 0 || coordStr.length() == 0) continue;

            // coordinates assumed "lat,lon"
            double lat = 0.0;
            double lon = 0.0;
            parseLatLon(coordStr, lat, lon);

            StopGeo geo;
            geo.nameNormalized = Utils::toUpper(name);
            geo.lat = lat;
            geo.lon = lon;
            geo.x = 0.f;
            geo.y = 0.f;
            if (stopGeosCount >= stopGeosCapacity) {
                expandStopGeosArray();
            }
            if (stopGeosCount < stopGeosCapacity) {
                stopGeos[stopGeosCount] = geo;
                stopGeosCount++;
            }

            if (lat < minLat) minLat = lat;
            if (lat > maxLat) maxLat = lat;
            if (lon < minLon) minLon = lon;
            if (lon > maxLon) maxLon = lon;
        }
        file.close();

        if (stopGeosCount == 0) {
            gridAssignCoords();
            return;
        }

        // Sort stops by latitude (rows) then longitude (columns) for grid layout
        for (int i = 0; i < stopGeosCount - 1; i++) {
            for (int j = i + 1; j < stopGeosCount; j++) {
                if (stopGeos[i].lat > stopGeos[j].lat) {
                    // Swap stops
                    StopGeo temp = stopGeos[i];
                    stopGeos[i] = stopGeos[j];
                    stopGeos[j] = temp;
                }
            }
        }
        
        // Hard-coded spacing for perfect visual layout
        const float spacingX = 1200.f;  // Horizontal spacing between stops in a row
        const float spacingY = 1200.f;  // Vertical spacing between rows
        const float startX = 500.f;     // Starting X position
        const float startY = 500.f;     // Starting Y position
        const int stopsPerRow = 3;      // Fixed: 3 stops per row
        const float padding = 300.f;    // Padding around the grid
        
        // Process stops in groups of 3 (rows), sorting each row by longitude
        int numRows = (stopGeosCount + stopsPerRow - 1) / stopsPerRow; // Ceiling division
        
        for (int row = 0; row < numRows; row++) {
            int rowStart = row * stopsPerRow;
            int rowEnd = (rowStart + stopsPerRow < stopGeosCount) ? rowStart + stopsPerRow : stopGeosCount;
            
            // Sort stops in this row by longitude (ascending) to determine column order
            for (int i = rowStart; i < rowEnd - 1; i++) {
                for (int j = i + 1; j < rowEnd; j++) {
                    if (stopGeos[i].lon > stopGeos[j].lon) {
                        // Swap stops within row
                        StopGeo temp = stopGeos[i];
                        stopGeos[i] = stopGeos[j];
                        stopGeos[j] = temp;
                    }
                }
            }
            
            // Assign hard-coded positions to stops in this row
            for (int i = rowStart; i < rowEnd; i++) {
                int col = i - rowStart; // Column within row (0, 1, or 2)
                stopGeos[i].x = startX + static_cast<float>(col) * spacingX;
                stopGeos[i].y = startY + static_cast<float>(row) * spacingY;
            }
        }
        
        // Calculate final bounds
        float minX = 1e9f, maxX = -1e9f;
        float minY = 1e9f, maxY = -1e9f;
        for (int i = 0; i < stopGeosCount; i++) {
            if (stopGeos[i].x < minX) minX = stopGeos[i].x;
            if (stopGeos[i].x > maxX) maxX = stopGeos[i].x;
            if (stopGeos[i].y < minY) minY = stopGeos[i].y;
            if (stopGeos[i].y > maxY) maxY = stopGeos[i].y;
        }
        
        // Update map view to fit the grid layout
        float finalWidth = maxX - minX + 2.f * padding;
        float finalHeight = maxY - minY + 2.f * padding;
        float finalCenterX = (minX + maxX) / 2.f;
        float finalCenterY = (minY + maxY) / 2.f;
        
        // Ensure minimum view size for visual appeal
        if (finalWidth < 2000.f) finalWidth = 2000.f;
        if (finalHeight < 2000.f) finalHeight = 2000.f;
        
        // Update the map view to fit the grid layout
        mapView.reset(sf::FloatRect(finalCenterX - finalWidth / 2.f, 
                                    finalCenterY - finalHeight / 2.f, 
                                    finalWidth, finalHeight));

        // Now map graph vertices to these coordinates (by normalized name)
        int n = transportGraph->getNumVertices();
        for (int v = 0; v < n && v < nodeCoordCount; v++) {
            string name = transportGraph->getVertexName(v);
            string normName = Utils::toUpper(name);

            bool found = false;
            for (int i = 0; i < stopGeosCount; i++) {
                if (stopGeos[i].nameNormalized == normName) {
                    nodeCoords[v].x = stopGeos[i].x;
                    nodeCoords[v].y = stopGeos[i].y;
                    nodeCoords[v].hasCoord = true;
                    found = true;
                    break;
                }
            }

            if (!found) {
                nodeCoords[v].hasCoord = false;
            }
        }
    }

    /**
     * [FUNCTION PURPOSE]
     * Parses latitude and longitude from comma-separated coordinate string.
     * Extracts numeric values from "lat,lon" format.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - String parsing where n is string length
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [PARAMETERS]
     * coordStr: Input string in "lat,lon" format
     * lat: Output reference for parsed latitude (set to 0.0 if parsing fails)
     * lon: Output reference for parsed longitude (set to 0.0 if parsing fails)
     */
    void parseLatLon(const string& coordStr, double& lat, double& lon) {
        lat = 0.0;
        lon = 0.0;
        string temp = coordStr;
        size_t commaPos = temp.find(',');
        if (commaPos == string::npos) return;

        string latStr = temp.substr(0, commaPos);
        string lonStr = temp.substr(commaPos + 1);

        std::stringstream ssLat(latStr);
        std::stringstream ssLon(lonStr);
        ssLat >> lat;
        ssLon >> lon;
    }

    /**
     * [FUNCTION PURPOSE]
     * Assigns coordinates to all graph vertices using structured city grid layout.
     * Creates organized road network with intersections and positions along roads.
     * Used as fallback when CSV coordinate data is unavailable.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V) - Iterates through all vertices to assign positions
     * Space Complexity: O(V) - Allocates temporary grid position arrays
     * 
     * [ALGORITHM LOGIC]
     * 1. Calculates grid dimensions based on vertex count
     * 2. Creates intersection points at road crossings
     * 3. Adds positions along horizontal and vertical roads between intersections
     * 4. Assigns vertices to intersections first (priority), then road positions
     * 5. Fills remaining vertices using simple grid pattern
     * 6. Calls enforceMinimumDistance() to prevent overlaps
     * 
     * [MEMORY MANAGEMENT]
     * Allocates temporary GridPos arrays for intersections and road positions.
     * Arrays are deleted before function returns.
     */
    void gridAssignCoords() {
        if (!transportGraph || !nodeCoords) return;

        int n = transportGraph->getNumVertices();
        if (n == 0) return;
        
        // Create a structured city grid with roads
        // Calculate grid dimensions based on number of nodes
        int gridCols = static_cast<int>(std::ceil(std::sqrt(n * 1.5f))); // Slightly more columns for better distribution
        int gridRows = static_cast<int>(std::ceil(static_cast<float>(n) / gridCols));
        
        // Road spacing - creates a city-like grid
        float roadSpacingX = 400.f; // Horizontal road spacing
        float roadSpacingY = 400.f; // Vertical road spacing
        float startX = 300.f;
        float startY = 300.f;
        
        // Create a list of grid positions (intersections and road positions)
        struct GridPos {
            float x;
            float y;
            bool used;
        };
        
        // First, create intersection points (where roads cross)
        int maxIntersections = gridCols * gridRows;
        GridPos* intersections = new GridPos[maxIntersections];
        int intersectionCount = 0;
        
        // Create intersection grid
        for (int row = 0; row < gridRows; row++) {
            for (int col = 0; col < gridCols; col++) {
                if (intersectionCount < maxIntersections) {
                    intersections[intersectionCount].x = startX + col * roadSpacingX;
                    intersections[intersectionCount].y = startY + row * roadSpacingY;
                    intersections[intersectionCount].used = false;
                    intersectionCount++;
                }
            }
        }
        
        // Also create positions along roads (between intersections)
        int roadPositions = 0;
        int maxRoadPositions = n * 2; // Extra positions for road segments
        GridPos* roadPos = new GridPos[maxRoadPositions];
        
        // Add positions along horizontal roads
        for (int row = 0; row < gridRows; row++) {
            for (int col = 0; col < gridCols - 1 && roadPositions < maxRoadPositions; col++) {
                float x1 = startX + col * roadSpacingX;
                float x2 = startX + (col + 1) * roadSpacingX;
                float y = startY + row * roadSpacingY;
                
                // Add 1-2 positions between intersections
                roadPos[roadPositions].x = x1 + (x2 - x1) * 0.33f;
                roadPos[roadPositions].y = y;
                roadPos[roadPositions].used = false;
                roadPositions++;
                
                if (roadPositions < maxRoadPositions) {
                    roadPos[roadPositions].x = x1 + (x2 - x1) * 0.67f;
                    roadPos[roadPositions].y = y;
                    roadPos[roadPositions].used = false;
                    roadPositions++;
                }
            }
        }
        
        // Add positions along vertical roads
        for (int col = 0; col < gridCols; col++) {
            for (int row = 0; row < gridRows - 1 && roadPositions < maxRoadPositions; row++) {
                float y1 = startY + row * roadSpacingY;
                float y2 = startY + (row + 1) * roadSpacingY;
                float x = startX + col * roadSpacingX;
                
                // Add 1-2 positions between intersections
                roadPos[roadPositions].x = x;
                roadPos[roadPositions].y = y1 + (y2 - y1) * 0.33f;
                roadPos[roadPositions].used = false;
                roadPositions++;
                
                if (roadPositions < maxRoadPositions) {
                    roadPos[roadPositions].x = x;
                    roadPos[roadPositions].y = y1 + (y2 - y1) * 0.67f;
                    roadPos[roadPositions].used = false;
                    roadPositions++;
                }
            }
        }
        
        // Assign nodes to grid positions
        // Priority: intersections first, then road positions
        int nodeIndex = 0;
        
        // First, assign to intersections (more important locations)
        for (int i = 0; i < intersectionCount && nodeIndex < n && nodeIndex < nodeCoordCount; i++) {
            nodeCoords[nodeIndex].x = intersections[i].x;
            nodeCoords[nodeIndex].y = intersections[i].y;
            nodeCoords[nodeIndex].hasCoord = true;
            nodeIndex++;
        }
        
        // Then, assign to road positions
        for (int i = 0; i < roadPositions && nodeIndex < n && nodeIndex < nodeCoordCount; i++) {
            nodeCoords[nodeIndex].x = roadPos[i].x;
            nodeCoords[nodeIndex].y = roadPos[i].y;
            nodeCoords[nodeIndex].hasCoord = true;
            nodeIndex++;
        }
        
        // If we still have nodes left, use a simple grid pattern
        int remaining = n - nodeIndex;
        if (remaining > 0) {
            int remainingCols = static_cast<int>(std::ceil(std::sqrt(static_cast<float>(remaining))));
            int remainingIndex = 0;
            for (int row = 0; row < gridRows && remainingIndex < remaining; row++) {
                for (int col = 0; col < remainingCols && remainingIndex < remaining && nodeIndex < n && nodeIndex < nodeCoordCount; col++) {
                    // Place in empty spaces between roads
                    float x = startX + col * (roadSpacingX * 0.5f) + roadSpacingX * 0.25f;
                    float y = startY + row * (roadSpacingY * 0.5f) + roadSpacingY * 0.25f;
                    nodeCoords[nodeIndex].x = x;
                    nodeCoords[nodeIndex].y = y;
                    nodeCoords[nodeIndex].hasCoord = true;
                    nodeIndex++;
                    remainingIndex++;
                }
            }
        }
        
        delete[] intersections;
        delete[] roadPos;
        
        // Enforce minimum distance after grid assignment
        enforceMinimumDistance();
    }

    /**
     * [FUNCTION PURPOSE]
     * Validates coordinate value to ensure it is a valid finite number within acceptable range.
     * Prevents NaN, infinity, and extreme values that could cause rendering issues.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple validation checks
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [PARAMETERS]
     * val: Coordinate value to validate
     * 
     * [RETURNS]
     * True if coordinate is valid (finite, not NaN, within -10000 to 10000 range), false otherwise
     */
    bool isValidCoord(float val) {
        return !std::isnan(val) && !std::isinf(val) && 
               val >= -10000.f && val <= 10000.f;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Enforces minimum distance between all node coordinates using repulsion algorithm.
     * Prevents overlapping nodes by moving them apart in multiple passes.
     * Preserves grid structure while resolving conflicts.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V^2 * P) - V = vertices, P = passes (typically 5)
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [ALGORITHM LOGIC]
     * Multi-pass approach:
     * 1. For each node, calculates repulsion forces from nearby nodes within minimum distance
     * 2. Applies movement with damping factor to prevent oscillation
     * 3. Repeats up to maxPasses times until no conflicts remain
     * 4. Final pass: forces direct separation for any remaining overlaps
     * 
     * [PARAMETERS]
     * minDistance: Minimum allowed distance between nodes (200.f for grid layout)
     * maxPasses: Maximum number of repulsion passes (5 to preserve grid structure)
     */
    void enforceMinimumDistance() {
        if (!transportGraph || !nodeCoords) return;
        int n = transportGraph->getNumVertices();
        const float minDistance = 200.f; // Reduced for structured grid (grid spacing is 400, so 200 allows nodes along roads)
        const int maxPasses = 5; // Reduced passes to preserve grid structure
        
        // Multiple passes to handle overlapping nodes
        for (int pass = 0; pass < maxPasses; pass++) {
            bool movedAny = false;
            
            for (int i = 0; i < n && i < nodeCoordCount; i++) {
                if (!nodeCoords[i].hasCoord) continue;
                if (!isValidCoord(nodeCoords[i].x) || !isValidCoord(nodeCoords[i].y)) {
                    nodeCoords[i].hasCoord = false;
                    continue;
                }
                
                float totalDx = 0.f;
                float totalDy = 0.f;
                int conflictCount = 0;
                
                // Check distance to all other nodes and calculate repulsion
                for (int j = 0; j < n && j < nodeCoordCount; j++) {
                    if (i == j || !nodeCoords[j].hasCoord) continue;
                    if (!isValidCoord(nodeCoords[j].x) || !isValidCoord(nodeCoords[j].y)) {
                        continue;
                    }
                    
                    float dx = nodeCoords[j].x - nodeCoords[i].x;
                    float dy = nodeCoords[j].y - nodeCoords[i].y;
                    float dist = std::sqrt(dx * dx + dy * dy);
                    
                    if (dist < minDistance && dist > 0.01f) {
                        // Calculate repulsion force (stronger when closer)
                        float overlap = minDistance - dist;
                        float force = overlap / dist; // Normalized direction
                        totalDx -= dx * force;
                        totalDy -= dy * force;
                        conflictCount++;
                    }
                }
                
                // Apply movement if there are conflicts
                if (conflictCount > 0) {
                    // Normalize and apply movement
                    float moveScale = 0.5f; // Damping factor
                    float newX = nodeCoords[i].x + totalDx * moveScale;
                    float newY = nodeCoords[i].y + totalDy * moveScale;
                    
                    // Only update if coordinates are valid
                    if (isValidCoord(newX) && isValidCoord(newY)) {
                        nodeCoords[i].x = newX;
                        nodeCoords[i].y = newY;
                        movedAny = true;
                    }
                }
            }
            
            // If no nodes moved, we're done
            if (!movedAny) break;
        }
        
        // Final pass: ensure no overlaps remain
        for (int i = 0; i < n && i < nodeCoordCount; i++) {
            if (!nodeCoords[i].hasCoord) continue;
            if (!isValidCoord(nodeCoords[i].x) || !isValidCoord(nodeCoords[i].y)) continue;
            
            for (int j = i + 1; j < n && j < nodeCoordCount; j++) {
                if (!nodeCoords[j].hasCoord) continue;
                if (!isValidCoord(nodeCoords[j].x) || !isValidCoord(nodeCoords[j].y)) continue;
                
                float dx = nodeCoords[j].x - nodeCoords[i].x;
                float dy = nodeCoords[j].y - nodeCoords[i].y;
                float dist = std::sqrt(dx * dx + dy * dy);
                
                if (dist < minDistance && dist > 0.01f) {
                    // Force separation - move both nodes apart
                    float angle = std::atan2(dy, dx);
                    if (dist < 0.01f) {
                        // If exactly overlapping, use random angle
                        angle = static_cast<float>(i * 137.508f) * 3.14159265f / 180.f;
                    }
                    float separation = (minDistance - dist) / 2.f;
                    
                    nodeCoords[i].x -= std::cos(angle) * separation;
                    nodeCoords[i].y -= std::sin(angle) * separation;
                    nodeCoords[j].x += std::cos(angle) * separation;
                    nodeCoords[j].y += std::sin(angle) * separation;
                    
                    // Clamp both
                    // No rigid clamping - allow natural spreading for visual appeal
                    // Only ensure coordinates are valid
                    if (!isValidCoord(nodeCoords[i].x) || !isValidCoord(nodeCoords[i].y)) {
                        // Skip if invalid
                        continue;
                    }
                    if (!isValidCoord(nodeCoords[j].x) || !isValidCoord(nodeCoords[j].y)) {
                        // Skip if invalid
                        continue;
                    }
                }
            }
        }
    }

    /**
     * [FUNCTION PURPOSE]
     * Ensures all graph vertices have valid coordinates by assigning grid positions.
     * Uses structured grid layout for vertices missing coordinates.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V) - Iterates through all vertices
     * Space Complexity: O(1) - Only modifies existing coordinate array
     * 
     * [ALGORITHM LOGIC]
     * Calculates grid dimensions based on vertex count, then assigns positions
     * at intersections or along roads. Validates existing coordinates and
     * replaces invalid ones. Calls enforceMinimumDistance() to prevent overlaps.
     */
    void ensureFallbackCoords() {
        if (!transportGraph || !nodeCoords) return;
        int n = transportGraph->getNumVertices();
        int gridCols = static_cast<int>(std::ceil(std::sqrt(n * 1.5f)));
        int gridRows = static_cast<int>(std::ceil(static_cast<float>(n) / gridCols));
        
        float roadSpacingX = 400.f;
        float roadSpacingY = 400.f;
        float startX = 300.f;
        float startY = 300.f;
        
        int nextGridIndex = 0;
        
        for (int i = 0; i < n && i < nodeCoordCount; i++) {
            if (!nodeCoords[i].hasCoord) {
                // Calculate position on structured grid
                int row = nextGridIndex / gridCols;
                int col = nextGridIndex % gridCols;
                
                // Place at intersection or along road
                if (nextGridIndex % 3 == 0) {
                    // Intersection
                    nodeCoords[i].x = startX + col * roadSpacingX;
                    nodeCoords[i].y = startY + row * roadSpacingY;
                } else if (nextGridIndex % 3 == 1) {
                    // Along horizontal road
                    nodeCoords[i].x = startX + col * roadSpacingX + roadSpacingX * 0.33f;
                    nodeCoords[i].y = startY + row * roadSpacingY;
                } else {
                    // Along vertical road
                    nodeCoords[i].x = startX + col * roadSpacingX;
                    nodeCoords[i].y = startY + row * roadSpacingY + roadSpacingY * 0.33f;
                }
                
                nodeCoords[i].hasCoord = true;
                nextGridIndex++;
            } else {
                // Validate existing coordinates
                if (!isValidCoord(nodeCoords[i].x) || !isValidCoord(nodeCoords[i].y)) {
                    // Reset invalid coordinates using structured grid
                    int row = nextGridIndex / gridCols;
                    int col = nextGridIndex % gridCols;
                    
                    if (nextGridIndex % 3 == 0) {
                        nodeCoords[i].x = startX + col * roadSpacingX;
                        nodeCoords[i].y = startY + row * roadSpacingY;
                    } else if (nextGridIndex % 3 == 1) {
                        nodeCoords[i].x = startX + col * roadSpacingX + roadSpacingX * 0.33f;
                        nodeCoords[i].y = startY + row * roadSpacingY;
                    } else {
                        nodeCoords[i].x = startX + col * roadSpacingX;
                        nodeCoords[i].y = startY + row * roadSpacingY + roadSpacingY * 0.33f;
                    }
                    
                    nodeCoords[i].hasCoord = true;
                    nextGridIndex++;
                }
            }
        }
        
        // Enforce minimum distance after all coordinates are set
        enforceMinimumDistance();
        enforceMinimumDistance(); // Second pass for better results
    }
    
    // ---------------------------------------------------------------------
    // Tile-based grid system functions
    // ---------------------------------------------------------------------
    
    /**
     * [FUNCTION PURPOSE]
     * Ensures all stops with coordinates are connected in the graph using DFS.
     * Connects disconnected components and unconnected stops to nearest neighbors.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V^2) - DFS for each component, then nearest neighbor search
     * Space Complexity: O(V) - Allocates visited and connection tracking arrays
     * 
     * [ALGORITHM LOGIC]
     * Uses DFS to identify connected components. If multiple components exist,
     * connects them sequentially. For unconnected stops, finds nearest neighbor
     * and adds bidirectional edges. Manual stack-based DFS avoids recursion overhead.
     * 
     * [MEMORY MANAGEMENT]
     * Allocates temporary arrays (hasCoords, hasConnections, visited, stack)
     * for algorithm execution. All arrays are deleted before function returns.
     */
    void ensureAllStopsConnected() {
        if (!transportGraph || !nodeCoords) return;
        
        int n = transportGraph->getNumVertices();
        if (n == 0) return;
        
        bool* hasCoords = new bool[n];
        int validStopCount = 0;
        for (int i = 0; i < n; i++) {
            hasCoords[i] = (i < nodeCoordCount && nodeCoords[i].hasCoord && 
                           isValidCoord(nodeCoords[i].x) && isValidCoord(nodeCoords[i].y));
            if (hasCoords[i]) validStopCount++;
        }
        
        if (validStopCount < 2) {
            delete[] hasCoords;
            return; // Need at least 2 stops to connect
        }
        
        // Check which stops have no connections
        bool* hasConnections = new bool[n];
        for (int i = 0; i < n; i++) {
            hasConnections[i] = false;
            if (!hasCoords[i]) continue;
            
            // Check if this stop has any edges
            GraphNode* adj = transportGraph->adjList[i];
            while (adj) {
                int j = adj->vertex;
                if (j >= 0 && j < n && hasCoords[j]) {
                    hasConnections[i] = true;
                    break;
                }
                adj = adj->next;
            }
        }
        
        // Connect unconnected stops to their nearest neighbor
        int connectionsAdded = 0;
        for (int i = 0; i < n; i++) {
            if (!hasCoords[i] || hasConnections[i]) continue;
            
            // Find nearest stop with coordinates
            float minDist = 1e9f;
            int nearestStop = -1;
            
            for (int j = 0; j < n; j++) {
                if (i == j || !hasCoords[j]) continue;
                
                float dx = nodeCoords[j].x - nodeCoords[i].x;
                float dy = nodeCoords[j].y - nodeCoords[i].y;
                float dist = std::sqrt(dx * dx + dy * dy);
                
                if (dist < minDist) {
                    minDist = dist;
                    nearestStop = j;
                }
            }
            
            // Connect to nearest stop
            if (nearestStop >= 0) {
                // Calculate weight based on distance (convert pixels to approximate km)
                // Assuming roughly 1 pixel = 0.01 km for visual scaling
                double weight = static_cast<double>(minDist) * 0.01;
                if (weight < 1.0) weight = 1.0; // Minimum 1km
                
                transportGraph->addEdge(i, nearestStop, weight);
                transportGraph->addEdge(nearestStop, i, weight); // Bidirectional
                connectionsAdded++;
            }
        }
        
        // If there are still isolated components, create a minimum spanning tree
        // by connecting each component to the nearest component
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++) visited[i] = false;
        
        // Identify connected components using manual stack-based DFS
        int componentCount = 0;
        for (int start = 0; start < n; start++) {
            if (!hasCoords[start] || visited[start]) continue;
            
            int* stack = new int[n];
            int stackTop = 0;
            stack[stackTop++] = start;
            visited[start] = true;
            
            while (stackTop > 0) {
                int current = stack[--stackTop];
                
                GraphNode* adj = transportGraph->adjList[current];
                while (adj) {
                    int neighbor = adj->vertex;
                    if (neighbor >= 0 && neighbor < n && hasCoords[neighbor] && !visited[neighbor]) {
                        visited[neighbor] = true;
                        stack[stackTop++] = neighbor;
                    }
                    adj = adj->next;
                }
            }
            
            delete[] stack;
            componentCount++;
        }
        
        // If there are multiple components, connect them
        if (componentCount > 1) {
            // Find representative node from each component
            int* componentRep = new int[componentCount];
            int repIndex = 0;
            
            for (int i = 0; i < n; i++) visited[i] = false;
            
            for (int start = 0; start < n && repIndex < componentCount; start++) {
                if (!hasCoords[start] || visited[start]) continue;
                
                componentRep[repIndex++] = start;
                
                // Mark all nodes in this component
                int* stack = new int[n];
                int stackTop = 0;
                stack[stackTop++] = start;
                visited[start] = true;
                
                while (stackTop > 0) {
                    int current = stack[--stackTop];
                    
                    GraphNode* adj = transportGraph->adjList[current];
                    while (adj) {
                        int neighbor = adj->vertex;
                        if (neighbor >= 0 && neighbor < n && hasCoords[neighbor] && !visited[neighbor]) {
                            visited[neighbor] = true;
                            stack[stackTop++] = neighbor;
                        }
                        adj = adj->next;
                    }
                }
                
                delete[] stack;
            }
            
            // Connect each component to the next one
            for (int i = 0; i < componentCount - 1; i++) {
                int from = componentRep[i];
                int to = componentRep[i + 1];
                
                float dx = nodeCoords[to].x - nodeCoords[from].x;
                float dy = nodeCoords[to].y - nodeCoords[from].y;
                float dist = std::sqrt(dx * dx + dy * dy);
                double weight = static_cast<double>(dist) * 0.01;
                if (weight < 1.0) weight = 1.0;
                
                transportGraph->addEdge(from, to, weight);
                transportGraph->addEdge(to, from, weight);
                connectionsAdded++;
            }
            
            delete[] componentRep;
        }
        
        delete[] visited;
        delete[] hasConnections;
        delete[] hasCoords;
        
        if (connectionsAdded > 0) {
            cout << "Connected " << connectionsAdded << " additional edges to ensure all stops are reachable." << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Adds specific connections between important stops (Blue Area, Lake View Park, etc.).
     * Creates intermediate waypoints for L-shaped paths when needed.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V) - Linear search to find stop indices
     * Space Complexity: O(1) - Only creates waypoint vertices if needed
     * 
     * [MEMORY MANAGEMENT]
     * May allocate new NodeCoord array if waypoint vertex is added.
     * Expands nodeCoords array using manual memory management.
     */
    void addSpecificConnections() {
        if (!transportGraph || !nodeCoords) return;
        
        int n = transportGraph->getNumVertices();
        if (n == 0) return;
        int blueAreaIndex = -1;
        int lakeViewIndex = -1;
        int f6SuperIndex = -1;
        int faisalMosqueIndex = -1;
        
        for (int i = 0; i < n; i++) {
            string name = Utils::toUpper(transportGraph->getVertexName(i));
            
            if (name.find("BLUE AREA") != string::npos) {
                blueAreaIndex = i;
            } else if (name.find("LAKE VIEW") != string::npos) {
                lakeViewIndex = i;
            } else if (name.find("F-6") != string::npos && name.find("SUPER") != string::npos) {
                f6SuperIndex = i;
            } else if (name.find("FAISAL") != string::npos && name.find("MOSQUE") != string::npos) {
                faisalMosqueIndex = i;
            }
        }
        
        // Add connection: Blue Area -> Lake View Park
        if (blueAreaIndex >= 0 && lakeViewIndex >= 0) {
            if (blueAreaIndex < nodeCoordCount && lakeViewIndex < nodeCoordCount &&
                nodeCoords[blueAreaIndex].hasCoord && nodeCoords[lakeViewIndex].hasCoord) {
                
                float dx = nodeCoords[lakeViewIndex].x - nodeCoords[blueAreaIndex].x;
                float dy = nodeCoords[lakeViewIndex].y - nodeCoords[blueAreaIndex].y;
                float dist = std::sqrt(dx * dx + dy * dy);
                double weight = static_cast<double>(dist) * 0.01;
                if (weight < 1.0) weight = 1.0;
                
                // Check if edge already exists
                if (transportGraph->getEdgeWeight(blueAreaIndex, lakeViewIndex) == 0.0) {
                    transportGraph->addEdge(blueAreaIndex, lakeViewIndex, weight);
                    transportGraph->addEdge(lakeViewIndex, blueAreaIndex, weight); // Bidirectional
                    cout << "Added connection: Blue Area <-> Lake View Park" << endl;
                }
            }
        }
        
        // Add connection: F-6 Super Market -> Lake View Park (via intermediate waypoint above F-6 Super)
        // This creates a road that goes up first from F-6 Super, then connects to Lake View Park
        if (lakeViewIndex >= 0 && f6SuperIndex >= 0) {
            if (lakeViewIndex < nodeCoordCount && f6SuperIndex < nodeCoordCount &&
                nodeCoords[lakeViewIndex].hasCoord && nodeCoords[f6SuperIndex].hasCoord) {
                
                // Create an intermediate waypoint directly above F-6 Super
                // Position it at the same X coordinate but higher Y (smaller Y value = up/north)
                float f6X = nodeCoords[f6SuperIndex].x;
                float f6Y = nodeCoords[f6SuperIndex].y;
                float lakeX = nodeCoords[lakeViewIndex].x;
                float lakeY = nodeCoords[lakeViewIndex].y;
                
                // Calculate intermediate point: same X as F-6 Super, Y between F-6 Super and Lake View Park
                // But positioned above F-6 Super (smaller Y)
                float intermediateY = f6Y - std::abs(lakeY - f6Y) * 0.4f; // Go up 40% of the distance
                float intermediateX = f6X; // Same X as F-6 Super
                
                // Add intermediate waypoint vertex
                int waypointIndex = transportGraph->addVertex("F6_TO_LAKEVIEW_WAYPOINT");
                if (waypointIndex >= 0) {
                    // Expand nodeCoords array if needed
                    if (waypointIndex >= nodeCoordCount) {
                        int oldCapacity = nodeCoordCount;
                        int newCapacity = waypointIndex + 100;
                        NodeCoord* newCoords = new NodeCoord[newCapacity];
                        for (int i = 0; i < oldCapacity; i++) {
                            newCoords[i] = nodeCoords[i];
                        }
                        for (int i = oldCapacity; i < newCapacity; i++) {
                            newCoords[i].hasCoord = false;
                            newCoords[i].x = 0.0f;
                            newCoords[i].y = 0.0f;
                        }
                        delete[] nodeCoords;
                        nodeCoords = newCoords;
                        nodeCoordCount = newCapacity;
                    }
                    
                    // Set coordinates for waypoint
                    nodeCoords[waypointIndex].x = intermediateX;
                    nodeCoords[waypointIndex].y = intermediateY;
                    nodeCoords[waypointIndex].hasCoord = true;
                    
                    // Connect F-6 Super -> Waypoint (vertical up)
                    float dist1 = std::abs(intermediateY - f6Y);
                    double weight1 = static_cast<double>(dist1) * 0.01;
                    if (weight1 < 1.0) weight1 = 1.0;
                    
                    if (transportGraph->getEdgeWeight(f6SuperIndex, waypointIndex) == 0.0) {
                        transportGraph->addEdge(f6SuperIndex, waypointIndex, weight1);
                        transportGraph->addEdge(waypointIndex, f6SuperIndex, weight1); // Bidirectional
                    }
                    
                    // Connect Waypoint -> Lake View Park
                    float dx2 = lakeX - intermediateX;
                    float dy2 = lakeY - intermediateY;
                    float dist2 = std::sqrt(dx2 * dx2 + dy2 * dy2);
                    double weight2 = static_cast<double>(dist2) * 0.01;
                    if (weight2 < 1.0) weight2 = 1.0;
                    
                    if (transportGraph->getEdgeWeight(waypointIndex, lakeViewIndex) == 0.0) {
                        transportGraph->addEdge(waypointIndex, lakeViewIndex, weight2);
                        transportGraph->addEdge(lakeViewIndex, waypointIndex, weight2); // Bidirectional
                    }
                    
                    cout << "Added extended road: F-6 Super Market -> (up) -> Lake View Park" << endl;
                } else {
                    // Fallback: direct connection if waypoint creation fails
                    float dx = nodeCoords[f6SuperIndex].x - nodeCoords[lakeViewIndex].x;
                    float dy = nodeCoords[f6SuperIndex].y - nodeCoords[lakeViewIndex].y;
                    float dist = std::sqrt(dx * dx + dy * dy);
                    double weight = static_cast<double>(dist) * 0.01;
                    if (weight < 1.0) weight = 1.0;
                    
                    if (transportGraph->getEdgeWeight(lakeViewIndex, f6SuperIndex) == 0.0) {
                        transportGraph->addEdge(lakeViewIndex, f6SuperIndex, weight);
                        transportGraph->addEdge(f6SuperIndex, lakeViewIndex, weight); // Bidirectional
                        cout << "Added connection: Lake View Park <-> F-6 Super Market" << endl;
                    }
                }
            }
        }
        
        // Add connection: Faisal Mosque -> F-6 Super Market
        if (faisalMosqueIndex >= 0 && f6SuperIndex >= 0) {
            if (faisalMosqueIndex < nodeCoordCount && f6SuperIndex < nodeCoordCount &&
                nodeCoords[faisalMosqueIndex].hasCoord && nodeCoords[f6SuperIndex].hasCoord) {
                
                float dx = nodeCoords[f6SuperIndex].x - nodeCoords[faisalMosqueIndex].x;
                float dy = nodeCoords[f6SuperIndex].y - nodeCoords[faisalMosqueIndex].y;
                float dist = std::sqrt(dx * dx + dy * dy);
                double weight = static_cast<double>(dist) * 0.01;
                if (weight < 1.0) weight = 1.0;
                
                // Check if edge already exists
                if (transportGraph->getEdgeWeight(faisalMosqueIndex, f6SuperIndex) == 0.0) {
                    transportGraph->addEdge(faisalMosqueIndex, f6SuperIndex, weight);
                    transportGraph->addEdge(f6SuperIndex, faisalMosqueIndex, weight); // Bidirectional
                    cout << "Added connection: Faisal Mosque <-> F-6 Super Market" << endl;
                }
            }
        }
    }
    
    // ---------------------------------------------------------------------
    // Road system functions
    // ---------------------------------------------------------------------
    
    /**
     * [FUNCTION PURPOSE]
     * Converts world X coordinate to tile grid X coordinate.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple arithmetic operation
     * 
     * [PARAMETERS]
     * worldX: World coordinate X value in pixels
     * 
     * [RETURNS]
     * Tile grid X coordinate
     */
    int worldToTileX(float worldX) const {
        return static_cast<int>((worldX - mapOffsetX * TILE_SIZE) / TILE_SIZE);
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Converts world Y coordinate to tile grid Y coordinate.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple arithmetic operation
     * 
     * [PARAMETERS]
     * worldY: World coordinate Y value in pixels
     * 
     * [RETURNS]
     * Tile grid Y coordinate
     */
    int worldToTileY(float worldY) const {
        return static_cast<int>((worldY - mapOffsetY * TILE_SIZE) / TILE_SIZE);
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Converts tile grid X coordinate to world X coordinate (center of tile).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple arithmetic operation
     * 
     * [PARAMETERS]
     * tileX: Tile grid X coordinate
     * 
     * [RETURNS]
     * World coordinate X value in pixels
     */
    float tileToWorldX(int tileX) const {
        return static_cast<float>(tileX * TILE_SIZE + mapOffsetX * TILE_SIZE);
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Converts tile grid Y coordinate to world Y coordinate (center of tile).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple arithmetic operation
     * 
     * [PARAMETERS]
     * tileY: Tile grid Y coordinate
     * 
     * [RETURNS]
     * World coordinate Y value in pixels
     */
    float tileToWorldY(int tileY) const {
        return static_cast<float>(tileY * TILE_SIZE + mapOffsetY * TILE_SIZE);
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Retrieves road tile type at specified tile coordinates with bounds checking.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array access with bounds check
     * 
     * [PARAMETERS]
     * tileX: Tile grid X coordinate
     * tileY: Tile grid Y coordinate
     * 
     * [RETURNS]
     * RoadTileType enum value, or ROAD_NONE if out of bounds or roadMap is null
     */
    RoadTileType getRoadTile(int tileX, int tileY) const {
        if (!roadMap || tileX < 0 || tileX >= mapWidth || tileY < 0 || tileY >= mapHeight) {
            return ROAD_NONE;
        }
        return roadMap[tileY * MAX_MAP_WIDTH + tileX];
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Sets road tile type at specified tile coordinates, expanding map bounds if needed.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array access and simple bounds update
     * 
     * [PARAMETERS]
     * tileX: Tile grid X coordinate
     * tileY: Tile grid Y coordinate
     * type: RoadTileType enum value to set
     * 
     * [MEMORY MANAGEMENT]
     * Does not allocate memory. Updates mapWidth/mapHeight if tile is beyond current bounds.
     * Uses flattened 2D array indexing: roadMap[y * MAX_MAP_WIDTH + x]
     */
    void setRoadTile(int tileX, int tileY, RoadTileType type) {
        if (!roadMap || tileX < 0 || tileX >= MAX_MAP_WIDTH || tileY < 0 || tileY >= MAX_MAP_HEIGHT) {
            return;
        }
        if (tileX >= mapWidth) mapWidth = tileX + 1;
        if (tileY >= mapHeight) mapHeight = tileY + 1;
        roadMap[tileY * MAX_MAP_WIDTH + tileX] = type;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Initializes road map array and calculates map bounds from node coordinates.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V) - Iterates through all vertices to find bounds
     * Space Complexity: O(W*H) - Allocates road map array
     * 
     * [MEMORY MANAGEMENT]
     * Deletes existing roadMap if present, then allocates new array.
     * Uses flattened 2D array (roadMap[y * MAX_MAP_WIDTH + x]) for efficient access.
     */
    void initializeRoadMap() {
        if (roadMap) {
            delete[] roadMap;
        }
        roadMap = new RoadTileType[MAX_MAP_WIDTH * MAX_MAP_HEIGHT];
        if (!roadMap) {
            cerr << "Error: Failed to allocate road map!" << endl;
            return;
        }
        
        // Initialize all tiles to ROAD_NONE (empty terrain)
        for (int i = 0; i < MAX_MAP_WIDTH * MAX_MAP_HEIGHT; i++) {
            roadMap[i] = ROAD_NONE;
        }
        
        mapWidth = 0;
        mapHeight = 0;
        
        // Calculate map bounds by finding min/max coordinates of all graph vertices
        if (!transportGraph || !nodeCoords) return;
        
        int n = transportGraph->getNumVertices();
        if (n == 0) return;
        
        float minX = 1e9f, maxX = -1e9f;
        float minY = 1e9f, maxY = -1e9f;
        
        for (int i = 0; i < n && i < nodeCoordCount; i++) {
            if (!nodeCoords[i].hasCoord) continue;
            if (!isValidCoord(nodeCoords[i].x) || !isValidCoord(nodeCoords[i].y)) continue;
            
            if (nodeCoords[i].x < minX) minX = nodeCoords[i].x;
            if (nodeCoords[i].x > maxX) maxX = nodeCoords[i].x;
            if (nodeCoords[i].y < minY) minY = nodeCoords[i].y;
            if (nodeCoords[i].y > maxY) maxY = nodeCoords[i].y;
        }
        
        // Add 5-tile padding around map bounds for edge rendering
        minX -= TILE_SIZE * 5;
        minY -= TILE_SIZE * 5;
        maxX += TILE_SIZE * 5;
        maxY += TILE_SIZE * 5;
        
        // Convert world bounds to tile grid coordinates and calculate map dimensions
        mapOffsetX = static_cast<int>(minX / TILE_SIZE);
        mapOffsetY = static_cast<int>(minY / TILE_SIZE);
        mapWidth = static_cast<int>((maxX - minX) / TILE_SIZE) + 1;
        mapHeight = static_cast<int>((maxY - minY) / TILE_SIZE) + 1;
        
        // Clamp dimensions to maximum allowed size to prevent array overflow
        if (mapWidth > MAX_MAP_WIDTH) mapWidth = MAX_MAP_WIDTH;
        if (mapHeight > MAX_MAP_HEIGHT) mapHeight = MAX_MAP_HEIGHT;
    }
    
    // Build road grid from graph connections
    /**
     * [FUNCTION PURPOSE]
     * Builds tile-based road grid from graph edges using autotiling algorithm.
     * Converts graph edges to road tiles with proper corner/T-junction detection.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V + E) - Iterates through all vertices and edges
     * Space Complexity: O(W*H) - Road map array allocation
     * 
     * [ALGORITHM LOGIC]
     * For each graph edge, draws road tiles along the path using Bresenham-like
     * line algorithm. Autotiling examines neighbor tiles to determine correct
     * tile type (straight, corner, T-junction, intersection).
     * 
     * [MEMORY MANAGEMENT]
     * Uses initializeRoadMap() to allocate road map array. Road tiles are stored
     * in flattened 2D array for efficient access.
     */
    void buildRoadGrid() {
        if (!transportGraph || !nodeCoords) return;
        
        initializeRoadMap();
        if (!roadMap) return;
        
        int n = transportGraph->getNumVertices();
        
        // First pass: Mark all road tiles between connected nodes
        for (int i = 0; i < n; i++) {
            if (!nodeCoords[i].hasCoord) continue;
            if (!isValidCoord(nodeCoords[i].x) || !isValidCoord(nodeCoords[i].y)) continue;
            
            GraphNode* adj = transportGraph->adjList[i];
            while (adj) {
                int j = adj->vertex;
                if (j < 0 || j >= n || j >= nodeCoordCount) {
                    adj = adj->next;
                    continue;
                }
                if (!nodeCoords[j].hasCoord) {
                    adj = adj->next;
                    continue;
                }
                if (!isValidCoord(nodeCoords[j].x) || !isValidCoord(nodeCoords[j].y)) {
                    adj = adj->next;
                    continue;
                }
                
                // Only process each edge once (i < j)
                if (i < j) {
                    int tileX1 = worldToTileX(nodeCoords[i].x);
                    int tileY1 = worldToTileY(nodeCoords[i].y);
                    int tileX2 = worldToTileX(nodeCoords[j].x);
                    int tileY2 = worldToTileY(nodeCoords[j].y);
                    
                    // Strict L-Shape Algorithm: Only orthogonal connections allowed
                    // Forbidden: diagonals (x+1, y+1), (x-1, y-1), etc.
                    // Allowed: (x+1, y), (x-1, y), (x, y+1), (x, y-1)
                    // This creates rectangular roads with no diagonals
                    
                    // L-Shape: Move horizontally first, then vertically
                    // Step 1: Move horizontally to match X coordinate
                    int startX = tileX1;
                    int endX = tileX2;
                    int y = tileY1;
                    int stepX = (startX < endX) ? 1 : -1;
                    
                    for (int x = startX; x != endX + stepX; x += stepX) {
                        // Mark as road (single tile only - no thickness)
                        if (getRoadTile(x, y) == ROAD_NONE) {
                            // Use ROAD_STRAIGHT_H as placeholder - autotiling will fix it
                            setRoadTile(x, y, ROAD_STRAIGHT_H);
                        }
                    }
                    
                    // Step 2: Move vertically to match Y coordinate
                    int startY = tileY1;
                    int endY = tileY2;
                    int x = tileX2; // Use the final X from horizontal movement
                    int stepY = (startY < endY) ? 1 : -1;
                    
                    for (int y2 = startY; y2 != endY + stepY; y2 += stepY) {
                        // Mark as road (single tile only - no thickness)
                        if (getRoadTile(x, y2) == ROAD_NONE) {
                            // Use ROAD_STRAIGHT_V as placeholder - autotiling will fix it
                            setRoadTile(x, y2, ROAD_STRAIGHT_V);
                        }
                    }
                }
                
                adj = adj->next;
            }
        }
        
        // Second pass: Apply autotiling to determine correct road tile types
        applyAutotiling();
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Applies autotiling algorithm to determine correct road tile types based on neighbor tiles.
     * Examines North, South, East, West neighbors to classify tiles as straight, corner, T-junction,
     * or intersection. Single-tile wide path system with proper neighbor checking.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(W*H) - Iterates through all tiles in map grid
     * Space Complexity: O(1) - Only uses local variables for neighbor checking
     * 
     * [ALGORITHM LOGIC]
     * For each road tile, counts adjacent road tiles (0-4 neighbors). Based on neighbor count and
     * positions, selects appropriate RoadTileType:
     * - 4 neighbors: Four-way intersection (ROAD_CROSS)
     * - 3 neighbors: T-junction (ROAD_T_UP/DOWN/LEFT/RIGHT based on missing direction)
     * - 2 neighbors: Corner or straight (ROAD_CORNER_* or ROAD_STRAIGHT_*)
     * - 1 neighbor: End of road (ROAD_STRAIGHT_H or ROAD_STRAIGHT_V)
     * - 0 neighbors: Isolated tile (defaults to ROAD_STRAIGHT_H)
     */
    void applyAutotiling() {
        if (!roadMap) return;
        
        for (int y = 0; y < mapHeight; y++) {
            for (int x = 0; x < mapWidth; x++) {
                RoadTileType current = getRoadTile(x, y);
                if (current == ROAD_NONE) continue;
                
                // Check neighbors: North, South, East, West
                bool hasNorth = (getRoadTile(x, y - 1) != ROAD_NONE);
                bool hasSouth = (getRoadTile(x, y + 1) != ROAD_NONE);
                bool hasEast = (getRoadTile(x + 1, y) != ROAD_NONE);
                bool hasWest = (getRoadTile(x - 1, y) != ROAD_NONE);
                
                int neighborCount = (hasNorth ? 1 : 0) + (hasSouth ? 1 : 0) + 
                                   (hasEast ? 1 : 0) + (hasWest ? 1 : 0);
                
                RoadTileType newType = ROAD_NONE;
                
                if (neighborCount == 4) {
                    // Four-way intersection: N + S + E + W
                    newType = ROAD_CROSS;
                } else if (neighborCount == 3) {
                    // T-junction: Any 3 neighbors
                    if (!hasNorth) newType = ROAD_T_DOWN;
                    else if (!hasEast) newType = ROAD_T_LEFT;
                    else if (!hasSouth) newType = ROAD_T_UP;
                    else newType = ROAD_T_RIGHT;
                } else if (neighborCount == 2) {
                    // Corner or straight road
                    if (hasNorth && hasSouth) {
                        // Vertical straight: North + South
                        newType = ROAD_STRAIGHT_V;
                    } else if (hasEast && hasWest) {
                        // Horizontal straight: East + West
                        newType = ROAD_STRAIGHT_H;
                    } else if (hasSouth && hasEast) {
                        // Top-Left Corner: South + East (road goes down and right)
                        newType = ROAD_CORNER_TL;
                    } else if (hasSouth && hasWest) {
                        // Top-Right Corner: South + West (road goes down and left)
                        newType = ROAD_CORNER_TR;
                    } else if (hasNorth && hasWest) {
                        // Bottom-Right Corner: North + West (road goes up and left)
                        newType = ROAD_CORNER_BR;
                    } else if (hasNorth && hasEast) {
                        // Bottom-Left Corner: North + East (road goes up and right)
                        newType = ROAD_CORNER_BL;
                    } else {
                        // Keep current type for other 2-neighbor patterns
                        newType = current;
                    }
                } else if (neighborCount == 1) {
                    // End of road - determine direction
                    if (hasEast || hasWest) newType = ROAD_STRAIGHT_H;
                    else newType = ROAD_STRAIGHT_V;
                } else {
                    // Isolated tile (0 neighbors) - keep as straight
                    newType = ROAD_STRAIGHT_H; // Default to horizontal
                }
                
                setRoadTile(x, y, newType);
            }
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Renders road tiles to screen using autotiling sprites. Only draws tiles visible within
     * current camera view for performance optimization. Selects appropriate sprite and rotation
     * based on RoadTileType determined by autotiling algorithm.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V*T) - V = visible tiles, T = tile type lookup (constant)
     * Space Complexity: O(1) - Only creates temporary sprite objects
     * 
     * [ALGORITHM LOGIC]
     * 1. Calculates visible tile range from camera view bounds
     * 2. Iterates through visible tiles only (viewport culling)
     * 3. For each road tile, selects sprite based on RoadTileType:
     *    - Straight roads: spriteStraightRoad with 0° or 90° rotation
     *    - Corners: spriteLeftTurnRoad or spriteRightTurnRoad with appropriate rotation
     *    - T-junctions/Intersections: spriteRoadIntersection with rotation based on missing direction
     * 4. Falls back to brown rectangle if sprite not loaded
     * 
     * [MEMORY MANAGEMENT]
     * Creates temporary sf::Sprite objects on stack for each tile. No heap allocation.
     */
    void drawRoadTiles() {
        if (!roadMap || !window) return;
        
        sf::Vector2f viewCenter = mapView.getCenter();
        sf::Vector2f viewSize = mapView.getSize();
        
        // Calculate visible tile range
        int startTileX = worldToTileX(viewCenter.x - viewSize.x / 2.f);
        int endTileX = worldToTileX(viewCenter.x + viewSize.x / 2.f) + 1;
        int startTileY = worldToTileY(viewCenter.y - viewSize.y / 2.f);
        int endTileY = worldToTileY(viewCenter.y + viewSize.y / 2.f) + 1;
        
        // Clamp to map bounds
        if (startTileX < 0) startTileX = 0;
        if (endTileX > mapWidth) endTileX = mapWidth;
        if (startTileY < 0) startTileY = 0;
        if (endTileY > mapHeight) endTileY = mapHeight;
        
        for (int y = startTileY; y < endTileY; y++) {
            for (int x = startTileX; x < endTileX; x++) {
                RoadTileType tileType = getRoadTile(x, y);
                if (tileType == ROAD_NONE) continue;
                
                float worldX = tileToWorldX(x);
                float worldY = tileToWorldY(y);
                
                // Select appropriate sprite based on tile type
                sf::Texture* roadTex = nullptr;
                float rotation = 0.f;
                
                // Get sprite and rotation based on tile type
                // The tile type was already determined by autotiling based on neighbors
                switch (tileType) {
                    case ROAD_STRAIGHT_H:
                        // Horizontal Straight: East + West
                        if (spriteStraightRoadLoaded) {
                            roadTex = &spriteStraightRoad;
                            rotation = 90.f; // Rotate 90° for horizontal
                        }
                        break;
                    case ROAD_STRAIGHT_V:
                        // Vertical Straight: North + South
                        if (spriteStraightRoadLoaded) {
                            roadTex = &spriteStraightRoad;
                            rotation = 0.f; // Default vertical orientation
                        }
                        break;
                    case ROAD_CORNER_TL:
                        // Top-Left Corner: South + East
                        // Left Turn Road.png connects Bottom (South) to Right (East)
                        if (spriteLeftTurnRoadLoaded) {
                            roadTex = &spriteLeftTurnRoad;
                            rotation = 0.f; // Default orientation
                        }
                        break;
                    case ROAD_CORNER_TR:
                        // Top-Right Corner: South + West
                        // Right Turn Road.png connects Bottom (South) to Left (West)
                        if (spriteRightTurnRoadLoaded) {
                            roadTex = &spriteRightTurnRoad;
                            rotation = 0.f; // Default orientation
                        }
                        break;
                    case ROAD_CORNER_BR:
                        // Bottom-Right Corner: North + West
                        // Left Turn Road.png rotated 180° connects Top (North) to Left (West)
                        if (spriteLeftTurnRoadLoaded) {
                            roadTex = &spriteLeftTurnRoad;
                            rotation = 180.f; // Flipped
                        }
                        break;
                    case ROAD_CORNER_BL:
                        // Bottom-Left Corner: North + East
                        // Right Turn Road.png rotated 180° connects Top (North) to Right (East)
                        if (spriteRightTurnRoadLoaded) {
                            roadTex = &spriteRightTurnRoad;
                            rotation = 180.f; // Flipped
                        }
                        break;
                    case ROAD_T_UP:
                    case ROAD_T_DOWN:
                    case ROAD_T_LEFT:
                    case ROAD_T_RIGHT:
                    case ROAD_CROSS:
                        // T-Junction or Intersection: Use Road Intersection.png
                        if (spriteRoadIntersectionLoaded) {
                            roadTex = &spriteRoadIntersection;
                            rotation = 0.f;
                            // Rotate T-junctions based on missing direction
                            if (tileType == ROAD_T_DOWN) rotation = 180.f;  // Missing North
                            else if (tileType == ROAD_T_LEFT) rotation = 270.f;  // Missing East
                            else if (tileType == ROAD_T_RIGHT) rotation = 90.f;  // Missing West
                            // ROAD_T_UP and ROAD_CROSS stay at 0°
                        }
                        break;
                    default:
                        break;
                }
                
                if (roadTex) {
                    sf::Sprite roadSprite(*roadTex);
                    roadSprite.setPosition(worldX + TILE_SIZE / 2.f, worldY + TILE_SIZE / 2.f);
                    sf::FloatRect bounds = roadSprite.getLocalBounds();
                    roadSprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
                    roadSprite.setRotation(rotation);
                    window->draw(roadSprite);
                } else {
                    // Fallback: draw brown rectangle
                    sf::RectangleShape roadRect(sf::Vector2f(TILE_SIZE, TILE_SIZE));
                    roadRect.setPosition(worldX, worldY);
                    roadRect.setFillColor(sf::Color(139, 90, 43));
                    window->draw(roadRect);
                }
            }
        }
    }

    // ---------------------------------------------------------------------
    // Sidebar buttons
    // ---------------------------------------------------------------------
    
    /**
     * [FUNCTION PURPOSE]
     * Builds sidebar button layout organized by category (Transport, Essential Services, etc.).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Fixed number of buttons to create
     * Space Complexity: O(1) - Buttons stored in pre-allocated array
     * 
     * [MEMORY MANAGEMENT]
     * Allocates ButtonSection array if not already allocated. Buttons are added
     * to buttons array using expandButtonsArray() if capacity exceeded.
     */
    void buildSidebarButtons() {
        buttonsCount = 0;
        buttonSectionsCount = 0;
        
        if (!buttonSections) {
            buttonSections = new ButtonSection[6];
            buttonSectionsCount = 6;
        }
        buttonSections[0].header = "TRANSPORT";
        buttonSections[0].category = CATEGORY_TRANSPORT;
        buttonSections[0].headerColor = sf::Color(0, 255, 255);
        buttonSections[0].startIndex = buttonsCount;
        addButton("Shortest Path", 1, CATEGORY_TRANSPORT, sf::Color(139, 90, 43)); // Brown
        addButton("Track Bus", 2, CATEGORY_TRANSPORT, sf::Color(160, 110, 60)); // Lighter brown
        addButton("Show All Buses", 26, CATEGORY_TRANSPORT, sf::Color(139, 90, 43)); // Brown
        addButton("Find Nearest Bus", 14, CATEGORY_TRANSPORT, sf::Color(160, 110, 60)); // Lighter brown
        buttonSections[0].count = buttonsCount - buttonSections[0].startIndex;
        
        // ESSENTIAL SERVICES Section
        buttonSections[1].header = "ESSENTIAL SERVICES";
        buttonSections[1].category = CATEGORY_ESSENTIAL_SERVICES;
        buttonSections[1].headerColor = sf::Color(0, 255, 100);
        buttonSections[1].startIndex = buttonsCount;
        addButton("Emergency Routing", 16, CATEGORY_ESSENTIAL_SERVICES, sf::Color(180, 100, 60)); // Reddish brown
        addButton("Emergency Hospital", 6, CATEGORY_ESSENTIAL_SERVICES, sf::Color(180, 100, 60)); // Reddish brown
        addButton("Find Medicine", 5, CATEGORY_ESSENTIAL_SERVICES, sf::Color(139, 90, 43)); // Brown
        addButton("Display Facilities", 12, CATEGORY_ESSENTIAL_SERVICES, sf::Color(160, 110, 60)); // Lighter brown
        addButton("Find Nearest Facility", 11, CATEGORY_ESSENTIAL_SERVICES, sf::Color(160, 110, 60)); // Lighter brown
        buttonSections[1].count = buttonsCount - buttonSections[1].startIndex;
        
        // CITY DATA Section
        buttonSections[2].header = "CITY DATA";
        buttonSections[2].category = CATEGORY_CITY_DATA;
        buttonSections[2].headerColor = sf::Color(255, 215, 0);
        buttonSections[2].startIndex = buttonsCount;
        addButton("Census Report", 8, CATEGORY_CITY_DATA, sf::Color(139, 90, 43)); // Brown
        addButton("Search Citizen", 7, CATEGORY_CITY_DATA, sf::Color(160, 110, 60)); // Lighter brown
        addButton("Top Schools", 3, CATEGORY_CITY_DATA, sf::Color(180, 130, 80)); // Medium brown
        addButton("School Hierarchy", 4, CATEGORY_CITY_DATA, sf::Color(180, 130, 80)); // Medium brown
        addButton("Population Heatmap", 15, CATEGORY_CITY_DATA, sf::Color(139, 90, 43)); // Brown
        buttonSections[2].count = buttonsCount - buttonSections[2].startIndex;
        
        // COMMERCIAL Section
        buttonSections[3].header = "COMMERCIAL";
        buttonSections[3].category = CATEGORY_COMMERCIAL;
        buttonSections[3].headerColor = sf::Color(200, 100, 255);
        buttonSections[3].startIndex = buttonsCount;
        addButton("Find Product", 9, CATEGORY_COMMERCIAL, sf::Color(160, 110, 60)); // Lighter brown
        addButton("Find Nearest Mall", 10, CATEGORY_COMMERCIAL, sf::Color(180, 130, 80)); // Medium brown
        buttonSections[3].count = buttonsCount - buttonSections[3].startIndex;
        
        // BONUS ANALYTICS Section
        buttonSections[4].header = "BONUS ANALYTICS";
        buttonSections[4].category = CATEGORY_SYSTEM;
        buttonSections[4].headerColor = sf::Color(255, 165, 0);
        buttonSections[4].startIndex = buttonsCount;
        addButton("Traffic Congestion", 19, CATEGORY_SYSTEM, sf::Color(139, 90, 43)); // Brown
        addButton("Resource Optimizer", 20, CATEGORY_SYSTEM, sf::Color(160, 110, 60)); // Lighter brown
        addButton("Response Time Calc", 21, CATEGORY_SYSTEM, sf::Color(180, 130, 80)); // Medium brown
        addButton("City Statistics", 22, CATEGORY_SYSTEM, sf::Color(139, 90, 43)); // Brown
        addButton("Route Efficiency", 23, CATEGORY_SYSTEM, sf::Color(160, 110, 60)); // Lighter brown
        addButton("Service Coverage", 24, CATEGORY_SYSTEM, sf::Color(180, 130, 80)); // Medium brown
        buttonSections[4].count = buttonsCount - buttonSections[4].startIndex;
        
        // SYSTEM Section
        if (!buttonSections) {
            buttonSections = new ButtonSection[6];
            buttonSectionsCount = 6;
        }
        buttonSections[5].header = "SYSTEM";
        buttonSections[5].category = CATEGORY_SYSTEM;
        buttonSections[5].headerColor = sf::Color(150, 150, 150);
        buttonSections[5].startIndex = buttonsCount;
        addButton("Toggle Connections", 25, CATEGORY_SYSTEM, sf::Color(139, 90, 43)); // Brown
        addButton("Airport/Rail Integration", 18, CATEGORY_SYSTEM, sf::Color(160, 110, 60)); // Lighter brown
        addButton("Clear All Visualizations", 27, CATEGORY_SYSTEM, sf::Color(180, 100, 60)); // Reddish brown
        addButton("Exit", 0, CATEGORY_SYSTEM, sf::Color(180, 100, 60)); // Reddish brown
        buttonSections[5].count = buttonsCount - buttonSections[5].startIndex;
    }

    /**
     * [FUNCTION PURPOSE]
     * Adds a button to the sidebar button array.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) amortized - O(n) when expansion occurs, O(1) otherwise
     * Space Complexity: O(1) - Only stores one button
     * 
     * [PARAMETERS]
     * label: Button text label
     * actionId: Action ID to trigger when clicked
     * category: Button category for grouping
     * iconColor: Color for button icon/legend
     */
    void addButton(const string& label, int actionId, int category, sf::Color iconColor) {
        if (buttonsCount >= buttonsCapacity) {
            expandButtonsArray();
        }
        if (buttonsCount < buttonsCapacity) {
            Button b;
            b.bounds = sf::FloatRect(0.f, 0.f, 0.f, 0.f);
            b.label = label;
            b.actionId = actionId;
            b.category = category;
            b.iconColor = iconColor;
            b.isActive = false;
            buttons[buttonsCount] = b;
            buttonsCount++;
        }
    }

    // ---------------------------------------------------------------------
    // Event handling
    // ---------------------------------------------------------------------
    /**
     * [FUNCTION PURPOSE]
     * Processes all SFML events including window close, keyboard input, mouse clicks.
     * Handles camera movement, zoom, button clicks, and text input.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) per event - Event queue processing
     * Space Complexity: O(1) - Only uses local event structure
     * 
     * [ALGORITHM LOGIC]
     * Polls event queue and routes events to appropriate handlers:
     * - Window close: Closes application
     * - Keyboard: Camera movement, zoom, escape to clear state
     * - Mouse: Button clicks, text input activation
     * - Text input: Character entry for search fields
     */
    void handleEvents() {
        sf::Event event;
        while (window->pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window->close();
            } else if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    overlayState = OVERLAY_NONE;
                    overlayScrollOffset = 0.f;
                    overlayMaxScroll = 0.f;
                    overlayContentZoom = 1.0f; // Reset zoom
                    inputMode = INPUT_NONE;
                    state = IDLE;
                    // Clear tracked buses when clearing path
                    for (int i = 0; i < trackedBusesCount; i++) {
                        if (trackedBuses[i].routeVertices) {
                            delete[] trackedBuses[i].routeVertices;
                            trackedBuses[i].routeVertices = nullptr;
                        }
                    }
                    trackedBusesCount = 0;
                    activePathEdgesCount = 0;
                    emergencyRoute.active = false;
                } else if (event.key.code == sf::Keyboard::Tab) {
                    sidebarVisible = !sidebarVisible;
                } else if (event.key.code == sf::Keyboard::F11) {
                    // Toggle fullscreen
                    toggleFullscreen();
                } else {
                    handleKeyboardCamera(event.key.code);
                }
            } else if (event.type == sf::Event::MouseWheelScrolled) {
                // Check if mouse is over sidebar for sidebar scrolling
                sf::Vector2i mousePixel = sf::Mouse::getPosition(*window);
                sf::Vector2f mouseView = window->mapPixelToCoords(mousePixel, window->getDefaultView());
                float sidebarWidth = 320.f;
                float xOffset = -sidebarCurrentOffset;
                
                if (sidebarVisible && mouseView.x >= xOffset && mouseView.x <= xOffset + sidebarWidth) {
                    // Scroll sidebar menu
                    float delta = event.mouseWheelScroll.delta;
                    sidebarScrollOffset -= delta * 30.f; // Scroll speed
                    if (sidebarScrollOffset < 0.f) sidebarScrollOffset = 0.f;
                    if (sidebarScrollOffset > sidebarMaxScroll) sidebarScrollOffset = sidebarMaxScroll;
                } else if (overlayState != OVERLAY_NONE) {
                    // Scroll overlay content
                    sf::Vector2i mousePixel = sf::Mouse::getPosition(*window);
                    sf::Vector2f mouseView = window->mapPixelToCoords(mousePixel, window->getDefaultView());
                    sf::Vector2u winSize = window->getSize();
                    float w = static_cast<float>(winSize.x);
                    float h = static_cast<float>(winSize.y);
                    float basePanelWidth = w * 0.6f;
                    float basePanelHeight = h * 0.6f;
                    float centerX = w * 0.5f;
                    float centerY = h * 0.5f;
                    float scaledWidth = basePanelWidth * overlayScale;
                    float scaledHeight = basePanelHeight * overlayScale;
                    float panelX = centerX - scaledWidth * 0.5f;
                    float panelY = centerY - scaledHeight * 0.5f;
                    
                    // Check if mouse is over overlay panel
                    if (mouseView.x >= panelX && mouseView.x <= panelX + scaledWidth &&
                        mouseView.y >= panelY && mouseView.y <= panelY + scaledHeight) {
                        // Check if Ctrl key is held for zoom, otherwise scroll
                        if (sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) || 
                            sf::Keyboard::isKeyPressed(sf::Keyboard::RControl)) {
                            // Zoom with mouse wheel
                            float delta = event.mouseWheelScroll.delta;
                            overlayContentZoom += delta * 0.1f;
                            overlayContentZoom = std::max(0.5f, std::min(2.0f, overlayContentZoom));
                        } else {
                            // Scroll overlay content
                            float delta = event.mouseWheelScroll.delta;
                            overlayScrollOffset -= delta * 24.f;
                            if (overlayScrollOffset < 0.f) overlayScrollOffset = 0.f;
                            if (overlayScrollOffset > overlayMaxScroll) overlayScrollOffset = overlayMaxScroll;
                        }
                    }
                } else {
                    handleZoom(event.mouseWheelScroll.delta);
                }
            } else if (event.type == sf::Event::MouseButtonPressed &&
                       event.mouseButton.button == sf::Mouse::Left) {
                // First, handle overlay close button and zoom buttons if visible
                sf::Vector2f mp(static_cast<float>(event.mouseButton.x),
                                static_cast<float>(event.mouseButton.y));
                if (overlayState != OVERLAY_NONE) {
                    if (overlayCloseBounds.contains(mp)) {
                        overlayState = OVERLAY_NONE;
                        overlayScrollOffset = 0.f;
                        overlayContentZoom = 1.0f; // Reset zoom when closing
                    } else if (overlayZoomInBounds.contains(mp)) {
                        overlayContentZoom = std::min(2.0f, overlayContentZoom + 0.2f);
                    } else if (overlayZoomOutBounds.contains(mp)) {
                        overlayContentZoom = std::max(0.5f, overlayContentZoom - 0.2f);
                    }
                } else if (inputMode != INPUT_NONE &&
                          inputCloseButtonBounds.contains(mp)) {
                    // Close input container
                    inputMode = INPUT_NONE;
                    pathSourceInput.reset();
                    pathDestInput.reset();
                    busIdInput.reset();
                } else {
                    // Check zoom control buttons (using stored bounds from drawZoomControls)
                    sf::Vector2f mpDefault = window->mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y), window->getDefaultView());
                    
                    if (zoomInButtonBounds.contains(mpDefault)) {
                        zoomMap(1.2f);
                    } else if (zoomOutButtonBounds.contains(mpDefault)) {
                        zoomMap(0.8f);
                    } else if (fullscreenButtonBounds.contains(mpDefault)) {
                        toggleFullscreen();
                    } else if (infoButtonBounds.contains(mpDefault)) {
                        showZoomControlsInfo();
                } else {
                    handleMouseClick(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
                    }
                }
            }

            // Route text events to active input boxes (default-view coordinates)
            if (inputMode == INPUT_PATH_SOURCE) {
                pathSourceInput.handleEvent(event, window);
            } else if (inputMode == INPUT_PATH_DEST) {
                pathDestInput.handleEvent(event, window);
            } else if (inputMode == INPUT_BUS_ID) {
                busIdInput.handleEvent(event, window);
            } else if (inputMode == INPUT_MEDICINE_NAME ||
                       inputMode == INPUT_PRODUCT_NAME ||
                       inputMode == INPUT_CITIZEN_CNIC ||
                       inputMode == INPUT_EMERGENCY_LOCATION ||
                       inputMode == INPUT_LOCATION_NEAREST_FACILITY ||
                       inputMode == INPUT_LOCATION_NEAREST_MALL ||
                       inputMode == INPUT_RESPONSE_TIME_LOCATION ||
                       inputMode == INPUT_LOCATION_NEAREST_BUS) {
                // Reuse busIdInput box for other single-field searches
                busIdInput.handleEvent(event, window);
            }
        }
    }

    /**
     * [FUNCTION PURPOSE]
     * Handles keyboard input for camera panning (WASD or arrow keys).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple key check and view update
     * 
     * [PARAMETERS]
     * key: SFML keyboard key code
     */
    void handleKeyboardCamera(sf::Keyboard::Key key) {
        float panAmount = 100.f;
        if (key == sf::Keyboard::W || key == sf::Keyboard::Up) {
            mapView.move(0.f, -panAmount);
        } else if (key == sf::Keyboard::S || key == sf::Keyboard::Down) {
            mapView.move(0.f, panAmount);
        } else if (key == sf::Keyboard::A || key == sf::Keyboard::Left) {
            mapView.move(-panAmount, 0.f);
        } else if (key == sf::Keyboard::D || key == sf::Keyboard::Right) {
            mapView.move(panAmount, 0.f);
        }
    }

    /**
     * [FUNCTION PURPOSE]
     * Handles mouse wheel zoom input, adjusting map view zoom level.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple zoom calculation
     * 
     * [PARAMETERS]
     * delta: Mouse wheel scroll delta (positive = zoom in, negative = zoom out)
     */
    void handleZoom(float delta) {
        if (delta > 0) {
            mapView.zoom(0.9f);
        } else if (delta < 0) {
            mapView.zoom(1.1f);
        }
    }

    /**
     * [FUNCTION PURPOSE]
     * Processes mouse click events, converting pixel coordinates to view coordinates
     * and triggering button actions if click is within sidebar.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Linear search through buttons array
     * 
     * [PARAMETERS]
     * mousePosPixels: Mouse position in window pixel coordinates
     */
    void handleMouseClick(const sf::Vector2i& mousePosPixels) {
        sf::Vector2u winSize = window->getSize();
        float sidebarWidth = winSize.x * sidebarWidthFraction;
        float effectiveSidebarX = -sidebarCurrentOffset;

        // Convert pixel coordinates to default view coordinates for UI interaction
        sf::Vector2f mouseView = window->mapPixelToCoords(mousePosPixels, window->getDefaultView());

        // Check if click is within sidebar bounds, then search for clicked button
        if (mouseView.x >= effectiveSidebarX &&
            mouseView.x <= effectiveSidebarX + sidebarWidth) {
            for (int i = 0; i < buttonsCount; i++) {
                const Button& b = buttons[i];
                if (b.contains(mouseView)) {
                    triggerAction(b.actionId);
                    break;
                }
            }
        }
    }

    // ---------------------------------------------------------------------
    // State transitions / actions
    // ---------------------------------------------------------------------
    
    /**
     * [FUNCTION PURPOSE]
     * Clears all active visualizations, deallocates dynamic arrays, and resets UI state.
     * Called when user requests to clear all visual overlays and return to idle state.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must iterate through tracked buses to deallocate routes
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Manually deletes routeVertices arrays for each tracked bus to prevent memory leaks.
     * Resets all visualization flags and animation progress values to initial state.
     */
    void clearAllVisualizations() {
        state = IDLE;
        
        // Clear shortest path visualization data
        activePathEdgesCount = 0;
        pathAnimationProgress = 0.0f;
        pathFadeInProgress = 0.0f;
        
        // Deallocate route vertices arrays for all tracked buses
        for (int i = 0; i < trackedBusesCount; i++) {
            if (trackedBuses[i].routeVertices) {
                delete[] trackedBuses[i].routeVertices;
                trackedBuses[i].routeVertices = nullptr;
            }
        }
        trackedBusesCount = 0;
        
        // Clear emergency route visualization
        emergencyRoute.active = false;
        
        // Reset overlay system state
        overlayState = OVERLAY_NONE;
        overlayScrollOffset = 0.f;
        overlayContentZoom = 1.0f;
        overlayMaxScroll = 0.f;
        inputMode = INPUT_NONE;
        
        // Disable all bonus module visualization overlays
        heatmapEnabled = false;
        trafficCongestionEnabled = false;
        resourceAllocationEnabled = false;
        routeEfficiencyEnabled = false;
        serviceCoverageEnabled = false;
        airportRailIntegrationEnabled = false;
        showBuildingConnections = false;
        
        // Reset alpha values for smooth fade-out animations
        heatmapAlpha = 0.0f;
        trafficAlpha = 0.0f;
        resourceAlpha = 0.0f;
        routeAlpha = 0.0f;
        serviceAlpha = 0.0f;
        airportAlpha = 0.0f;
        
        // Reset all button active states
        for (int i = 0; i < buttonsCount; i++) {
            buttons[i].isActive = false;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Dispatches action based on button actionId, activating appropriate input modes
     * or visualization features. Central routing function for all sidebar button interactions.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Switch statement with constant-time operations
     * Space Complexity: O(1) - Only sets state variables
     * 
     * [PARAMETERS]
     * actionId: Integer identifier for the action to trigger (matches button actionId)
     */
    void triggerAction(int actionId) {
        switch (actionId) {
            case 1: // Shortest Path
                inputMode = INPUT_PATH_SOURCE;
                pathSourceInput.reset();
                pathDestInput.reset();
                pathSourceInput.setActive(true);
                break;
            case 2: // Track Bus
                inputMode = INPUT_BUS_ID;
                busIdInput.reset();
                busIdInput.setActive(true);
                break;
            case 26: // Show All Buses
                activateAllBusesTracking();
                break;
            case 3: // Top Schools list overlay
                buildTopSchoolsOverlay();
                break;
            case 4: // School Hierarchy
                buildSchoolHierarchyOverlay();
                break;
            case 5: // Find Medicine
                inputMode = INPUT_MEDICINE_NAME;
                busIdInput.reset();
                busIdInput.setActive(true);
                break;
            case 6: // Emergency Hospital (shows recommended hospital, no input needed)
                activateEmergencyHospital();
                break;
            case 7: // Search Citizen
                inputMode = INPUT_CITIZEN_CNIC;
                busIdInput.reset();
                busIdInput.setActive(true);
                break;
            case 8: // Census Report
                buildCensusReportOverlay();
                break;
            case 9: // Find Product
                inputMode = INPUT_PRODUCT_NAME;
                busIdInput.reset();
                busIdInput.setActive(true);
                break;
            case 10: // Find Nearest Mall
                inputMode = INPUT_LOCATION_NEAREST_MALL;
                busIdInput.reset();
                busIdInput.setActive(true);
                break;
            case 11: // Find Nearest Facility
                inputMode = INPUT_LOCATION_NEAREST_FACILITY;
                busIdInput.reset();
                busIdInput.setActive(true);
                break;
            case 12: // Display Facilities
                buildFacilitiesOverlay();
                break;
            case 14: // Find Nearest Bus
                inputMode = INPUT_LOCATION_NEAREST_BUS;
                busIdInput.reset();
                busIdInput.setActive(true);
                break;
            case 15: // Population Heatmap toggle
                heatmapEnabled = !heatmapEnabled;
                if (heatmapEnabled) {
                    // Ensure sector population data is built
                    if (!sectorPopulations || sectorPopulationsCount == 0) {
                        buildSectorPopulationData();
                    }
                    // No table overlay - just show the heatmap visualization
                } else {
                    overlayState = OVERLAY_NONE;
                    overlayContentZoom = 1.0f; // Reset zoom
                }
                break;
            case 19: // Traffic Congestion Analyzer
                trafficCongestionEnabled = !trafficCongestionEnabled;
                if (trafficCongestionEnabled) {
                    buildTrafficCongestionData();
                }
                handleTrafficCongestion();
                break;
            case 20: // Resource Allocation Optimizer
                resourceAllocationEnabled = !resourceAllocationEnabled;
                if (resourceAllocationEnabled) {
                    buildResourceAllocationData();
                }
                handleResourceAllocation();
                break;
            case 21: // Emergency Response Time Calculator
                inputMode = INPUT_RESPONSE_TIME_LOCATION;
                busIdInput.reset();
                busIdInput.setActive(true);
                break;
            case 22: // City Statistics Dashboard
                handleCityStatistics();
                break;
            case 23: // Route Efficiency Analyzer
                routeEfficiencyEnabled = !routeEfficiencyEnabled;
                if (routeEfficiencyEnabled) {
                    buildRouteEfficiencyData();
                }
                handleRouteEfficiency();
                break;
            case 24: // Service Coverage Analyzer
                serviceCoverageEnabled = !serviceCoverageEnabled;
                if (serviceCoverageEnabled) {
                    buildServiceCoverageData();
                }
                handleServiceCoverage();
                break;
            case 25: // Toggle Building Connections
                showBuildingConnections = !showBuildingConnections;
                break;
            case 16: // Emergency Routing
                inputMode = INPUT_EMERGENCY_LOCATION;
                busIdInput.reset();
                busIdInput.setActive(true);
                break;
            case 17: // School Bus Simulation
                inputMode = INPUT_SCHOOL_BUS_ID;
                busIdInput.reset();
                busIdInput.setActive(true);
                break;
            case 18: // Airport/Rail Integration
                airportRailIntegrationEnabled = !airportRailIntegrationEnabled;
                handleAirportRailIntegration();
                break;
            case 27: // Clear All Visualizations
                clearAllVisualizations();
                break;
            case 0: // Exit
                window->close();
                break;
            default:
                // Other actions not yet visualized
                buildInfoOverlay("Feature Coming Soon",
                                 "This feature is being developed.\n"
                                 "Please check back in a future update.");
                break;
        }
    }

    /**
     * [FUNCTION PURPOSE]
     * Activates shortest path visualization between two stops using Dijkstra's algorithm.
     * Implements fuzzy matching for stop names to handle user input variations.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V^2) - Dijkstra's algorithm for shortest path calculation
     * Space Complexity: O(V + E) - Stores path edges and distance arrays
     * 
     * [PARAMETERS]
     * src: Source stop name (case-insensitive, supports fuzzy matching)
     * dest: Destination stop name (case-insensitive, supports fuzzy matching)
     * 
     * [ALGORITHM LOGIC]
     * 1. Normalize input strings and attempt exact vertex lookup
     * 2. If not found, use substring matching and similarity scoring
     * 3. Run Dijkstra's algorithm from source to destination
     * 4. Reconstruct path using parent array
     * 5. Convert path to edge list for visualization
     * 
     * [MEMORY MANAGEMENT]
     * Allocates temporary arrays (parent, dist, path) for Dijkstra execution.
     * All arrays are deleted before function returns. Path edges stored in activePathEdges.
     */
    void activateShortestPath(const std::string& src, const std::string& dest) {
        if (!transportGraph) {
            buildErrorOverlay("Error: Transport graph not initialized!");
            return;
        }

        int n = transportGraph->getNumVertices();
        if (n <= 0) {
            buildErrorOverlay("Error: Graph is empty. No stops loaded.");
            return;
        }

        // Normalize input for case-insensitive matching
        std::string srcNorm = Utils::toUpper(src);
        std::string destNorm = Utils::toUpper(dest);

        int srcIndex = transportGraph->findVertex(srcNorm);
        int destIndex = transportGraph->findVertex(destNorm);
        
        // Fuzzy matching for source: try substring match, then similarity scoring
        if (srcIndex == -1) {
            string bestMatch = "";
            double bestScore = 0.0;
            int bestIndex = -1;
            
            for (int i = 0; i < n; i++) {
                string stopName = transportGraph->getVertexName(i);
                string normalizedStop = Utils::toUpper(stopName);
                
                // First try substring matching
                if (normalizedStop.find(srcNorm) != string::npos || 
                    srcNorm.find(normalizedStop) != string::npos) {
                    bestMatch = stopName;
                    srcIndex = i;
                    break;
                }
                
                // Calculate similarity
                double score = Utils::calculateSimilarity(src, stopName);
                if (score > bestScore) {
                    bestScore = score;
                    bestMatch = stopName;
                    bestIndex = i;
                }
            }
            
            if (srcIndex == -1 && bestScore >= 0.6) {
                srcIndex = bestIndex;
            }
        }
        
        // Fuzzy matching for destination: try substring match, then similarity scoring
        if (destIndex == -1) {
            string bestMatch = "";
            double bestScore = 0.0;
            int bestIndex = -1;
            
            for (int i = 0; i < n; i++) {
                string stopName = transportGraph->getVertexName(i);
                string normalizedStop = Utils::toUpper(stopName);
                
                // First try substring matching
                if (normalizedStop.find(destNorm) != string::npos || 
                    destNorm.find(normalizedStop) != string::npos) {
                    bestMatch = stopName;
                    destIndex = i;
                    break;
                }
                
                // Calculate similarity
                double score = Utils::calculateSimilarity(dest, stopName);
                if (score > bestScore) {
                    bestScore = score;
                    bestMatch = stopName;
                    bestIndex = i;
                }
            }
            
            if (destIndex == -1 && bestScore >= 0.6) {
                destIndex = bestIndex;
            }
        }
        
        // Show error messages matching text-based system
        if (srcIndex == -1) {
            string* suggestions = new string[4];
            suggestions[0] = "Error: Source stop '" + src + "' not found.";
            suggestions[1] = "";
            suggestions[2] = "Did you mean one of these?";
            
            // Find top 3 similar stops
            struct MatchInfo {
                string name;
                double score = 0.0;
            };
            MatchInfo* matches = new MatchInfo[n];
            for (int i = 0; i < n; i++) {
                matches[i].name = transportGraph->getVertexName(i);
                matches[i].score = Utils::calculateSimilarity(src, matches[i].name);
            }
            
            // Simple bubble sort for top 3
            for (int i = 0; i < 3 && i < n - 1; i++) {
                for (int j = 0; j < n - 1 - i; j++) {
                    if (matches[j].score < matches[j + 1].score) {
                        MatchInfo temp = matches[j];
                        matches[j] = matches[j + 1];
                        matches[j + 1] = temp;
                    }
                }
            }
            
            int shown = 0;
            for (int i = 0; i < n && shown < 3; i++) {
                if (matches[i].score >= 0.3) {
                    std::ostringstream oss;
                    oss << "  - " << matches[i].name << " (similarity: " << (int)(matches[i].score * 100) << "%)";
                    if (shown + 3 < 4) {
                        suggestions[shown + 3] = oss.str();
                    }
                    shown++;
                }
            }
            if (shown == 0) {
                suggestions[3] = "  No similar stops found.";
            }
            
            setOverlay("Error", suggestions, 4, OVERLAY_ERROR);
            delete[] matches;
            delete[] suggestions;
            return;
        }
        
        if (destIndex == -1) {
            string* suggestions = new string[4];
            suggestions[0] = "Error: Destination stop '" + dest + "' not found.";
            suggestions[1] = "";
            suggestions[2] = "Did you mean one of these?";
            
            // Find top 3 similar stops
            struct MatchInfo {
                string name;
                double score = 0.0;
            };
            MatchInfo* matches = new MatchInfo[n];
            for (int i = 0; i < n; i++) {
                matches[i].name = transportGraph->getVertexName(i);
                matches[i].score = Utils::calculateSimilarity(dest, matches[i].name);
            }
            
            // Simple bubble sort for top 3
            for (int i = 0; i < 3 && i < n - 1; i++) {
                for (int j = 0; j < n - 1 - i; j++) {
                    if (matches[j].score < matches[j + 1].score) {
                        MatchInfo temp = matches[j];
                        matches[j] = matches[j + 1];
                        matches[j + 1] = temp;
                    }
                }
            }
            
            int shown = 0;
            for (int i = 0; i < n && shown < 3; i++) {
                if (matches[i].score >= 0.3) {
                    std::ostringstream oss;
                    oss << "  - " << matches[i].name << " (similarity: " << (int)(matches[i].score * 100) << "%)";
                    if (shown + 3 < 4) {
                        suggestions[shown + 3] = oss.str();
                    }
                    shown++;
                }
            }
            if (shown == 0) {
                suggestions[3] = "  No similar stops found.";
            }
            
            setOverlay("Error", suggestions, 4, OVERLAY_ERROR);
            delete[] matches;
            delete[] suggestions;
            return;
        }
        
        // Check if source and destination are the same
        if (srcIndex == destIndex) {
            string* lines = new string[2];
            lines[0] = "Source and destination are the same: " + transportGraph->getVertexName(srcIndex);
            lines[1] = "Distance: 0 km";
            setOverlay("Shortest Path", lines, 2, OVERLAY_SEARCH_RESULT);
            delete[] lines;
            return;
        }

        int* parent = new int[n];
        double* dist = new double[n];
        if (!parent || !dist) {
            if (parent) delete[] parent;
            if (dist) delete[] dist;
            return;
        }

        transportGraph->dijkstra(srcIndex, destIndex, parent, dist);

        const double INF = 999999.0;
        if (dist[destIndex] >= INF) {
            delete[] parent;
            delete[] dist;
            return;
        }

        // Save the distance before deleting the dist array
        double pathDistance = dist[destIndex];

        // Build visual path for rendering (reconstruct from parent array)
        int* vertices = new int[n];
        int verticesCount = 0;
        int current = destIndex;
        int guard = 0;
        while (current != -1 && guard < n) {
            if (verticesCount >= n) break;
            vertices[verticesCount] = current;
            verticesCount++;
            current = parent[current];
            guard++;
        }

        delete[] parent;
        delete[] dist;

        if (verticesCount < 2) {
            delete[] vertices;
            return;
        }

        // Reverse to src->dest order
        for (int i = 0; i < verticesCount / 2; i++) {
            int tmp = vertices[i];
            vertices[i] = vertices[verticesCount - 1 - i];
            vertices[verticesCount - 1 - i] = tmp;
        }
        
        // Recalculate distance by summing edge weights along the path (from source to destination) to verify accuracy
        double recalculatedDistance = 0.0;
        for (int i = 0; i + 1 < verticesCount; i++) {
            int from = vertices[i];
            int to = vertices[i + 1];
            double edgeWeight = transportGraph->getEdgeWeight(from, to);
            if (edgeWeight > 0.0) {
                recalculatedDistance += edgeWeight;
            }
        }
        
        // Use the recalculated distance if it's valid and different from Dijkstra's result (more accurate)
        // This ensures we use the actual sum of edge weights rather than any potential rounding issues
        if (recalculatedDistance > 0.0 && recalculatedDistance < INF) {
            pathDistance = recalculatedDistance;
        }

        // Build path edges for visualization
        activePathEdgesCount = 0;
        for (int i = 0; i + 1 < verticesCount; i++) {
            if (activePathEdgesCount >= activePathEdgesCapacity) {
                expandPathEdgesArray();
            }
            if (activePathEdgesCount < activePathEdgesCapacity) {
                PathEdge e;
                e.from = vertices[i];
                e.to = vertices[i + 1];
                activePathEdges[activePathEdgesCount] = e;
                activePathEdgesCount++;
            }
        }
        
        std::string pathString = "";
        for (int i = 0; i < verticesCount; i++) {
            if (i > 0) pathString += " -> ";
            pathString += transportGraph->getVertexName(vertices[i]);
        }
        
        int maxLines = 4 + (verticesCount - 1) * 2 + 2;
        string* lines = new string[maxLines];
        int lineIdx = 0;
        
        lines[lineIdx++] = "=== Shortest Path ===";
        lines[lineIdx++] = "From: " + transportGraph->getVertexName(srcIndex);
        lines[lineIdx++] = "To: " + transportGraph->getVertexName(destIndex);
        {
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(2) << "Total Distance: " << pathDistance << " km";
            lines[lineIdx++] = oss.str();
        }
        
        lines[lineIdx++] = "";
        lines[lineIdx++] = "Calculation Breakdown:";
        
        double accumulatedDist = 0.0;
        for (int i = 0; i + 1 < verticesCount && lineIdx < maxLines - 1; i++) {
            int from = vertices[i];
            int to = vertices[i + 1];
            double edgeWeight = transportGraph->getEdgeWeight(from, to);
            if (edgeWeight > 0.0) {
                accumulatedDist += edgeWeight;
                std::ostringstream oss1;
                oss1 << "  Segment " << (i + 1) << ": " 
                     << transportGraph->getVertexName(from) << " -> " 
                     << transportGraph->getVertexName(to);
                lines[lineIdx++] = oss1.str();
                
                std::ostringstream oss2;
                oss2 << "    Distance: " << std::fixed << std::setprecision(2) 
                     << edgeWeight << " km (Haversine)";
                lines[lineIdx++] = oss2.str();
            }
        }
        
        setOverlay("Shortest Path", lines, lineIdx, OVERLAY_SEARCH_RESULT);
        delete[] lines;
        
        delete[] vertices;

        pathPulseClock.restart();
        pathFadeInClock.restart();
        pathFadeInProgress = 0.0f;
        pathAnimationProgress = 0.0f;
        state = SHOWING_PATH;
    }

    // Helper function to build route for a bus and add it to tracking
    bool addBusToTracking(Bus* bus) {
        if (!bus || !transportGraph) return false;

        // Check if bus is already being tracked
        int existingIndex = findTrackedBusIndex(bus->busNo);
        if (existingIndex >= 0) {
            return false; // Already tracked
        }

        // Ensure we have space
        if (trackedBusesCount >= trackedBusesCapacity) {
            expandTrackedBusesArray();
        }
        if (trackedBusesCount >= trackedBusesCapacity) {
            return false; // Failed to expand
        }

        BusVisual& busVisual = trackedBuses[trackedBusesCount];
        busVisual.bus = bus;
        busVisual.routeVertices = nullptr;
        busVisual.routeVerticesCount = 0;
        busVisual.routeVerticesCapacity = 0;
        busVisual.currentSegment = 0;
        busVisual.t = 0.0f;
        busVisual.currentAngle = 0.0f;

        // Build route with shortest paths between consecutive stops
        StringNode* node = (bus->route ? bus->route->getHead() : nullptr);
        int prevVertex = -1;
        
        while (node) {
            std::string stopNameNorm = Utils::toUpper(node->data);
            int currentVertex = transportGraph->findVertex(stopNameNorm);
            
            if (currentVertex != -1) {
                if (prevVertex == -1) {
                    // First stop: just add it
                    if (busVisual.routeVerticesCount >= busVisual.routeVerticesCapacity) {
                        expandRouteVerticesArray(busVisual);
                    }
                    if (busVisual.routeVerticesCount < busVisual.routeVerticesCapacity) {
                        busVisual.routeVertices[busVisual.routeVerticesCount] = currentVertex;
                        busVisual.routeVerticesCount++;
                    }
                    prevVertex = currentVertex;
                } else {
                    // Compute shortest path from previous stop to current stop
                    int n = transportGraph->getNumVertices();
                    int* parent = new int[n];
                    double* dist = new double[n];
                    
                    if (parent && dist) {
                        transportGraph->dijkstra(prevVertex, currentVertex, parent, dist);
                        
                        // Reconstruct path from prevVertex to currentVertex
                        const double INF = 999999.0;
                        if (dist[currentVertex] < INF) {
                            // Path exists - reconstruct it
                            int* reversePath = new int[n];
                            int pathLength = 0;
                            int current = currentVertex;
                            
                            // Follow parent pointers back to prevVertex
                            while (current != -1 && pathLength < n) {
                                reversePath[pathLength] = current;
                                pathLength++;
                                if (current == prevVertex) {
                                    break;
                                }
                                current = parent[current];
                            }
                            
                            // Add path vertices in forward order with orthogonal waypoints
                            int lastVertex = prevVertex;
                            for (int i = pathLength - 2; i >= 0; i--) {
                                int nextVertex = reversePath[i];
                                if (nextVertex != lastVertex) {
                                    addOrthogonalPathSegment(busVisual, lastVertex, nextVertex);
                                    lastVertex = nextVertex;
                                }
                            }
                            
                            delete[] reversePath;
                        } else {
                            // No path found - check if there's a direct edge (fallback)
                            bool hasDirectEdge = false;
                            GraphNode* adj = transportGraph->adjList[prevVertex];
                            while (adj) {
                                if (adj->vertex == currentVertex) {
                                    hasDirectEdge = true;
                                    break;
                                }
                                adj = adj->next;
                            }
                            
                            if (hasDirectEdge) {
                                if (busVisual.routeVerticesCount >= busVisual.routeVerticesCapacity) {
                                    expandRouteVerticesArray(busVisual);
                                }
                                if (busVisual.routeVerticesCount < busVisual.routeVerticesCapacity) {
                                    busVisual.routeVertices[busVisual.routeVerticesCount] = currentVertex;
                                    busVisual.routeVerticesCount++;
                                }
                            }
                        }
                        
                        delete[] parent;
                        delete[] dist;
                    }
                    
                    prevVertex = currentVertex;
                }
            }
            node = node->next;
        }

        if (busVisual.routeVerticesCount < 2) {
            if (busVisual.routeVertices) {
                delete[] busVisual.routeVertices;
                busVisual.routeVertices = nullptr;
            }
            busVisual.routeVerticesCount = 0;
            busVisual.routeVerticesCapacity = 0;
            return false;
        }

        // Clean up route: remove consecutive duplicate vertices
        int* cleanedRoute = new int[busVisual.routeVerticesCount];
        int cleanedCount = 0;
        int lastVertex = -1;
        
        for (int i = 0; i < busVisual.routeVerticesCount; i++) {
            int currentVertex = busVisual.routeVertices[i];
            if (currentVertex != lastVertex) {
                cleanedRoute[cleanedCount] = currentVertex;
                cleanedCount++;
                lastVertex = currentVertex;
            }
        }
        
        // Replace route with cleaned version
        if (cleanedCount >= 2) {
            delete[] busVisual.routeVertices;
            busVisual.routeVertices = cleanedRoute;
            busVisual.routeVerticesCount = cleanedCount;
            busVisual.routeVerticesCapacity = cleanedCount;
        } else {
            delete[] cleanedRoute;
            if (busVisual.routeVertices) {
                delete[] busVisual.routeVertices;
                busVisual.routeVertices = nullptr;
            }
            busVisual.routeVerticesCount = 0;
            busVisual.routeVerticesCapacity = 0;
            return false;
        }

        trackedBusesCount++;
        return true;
    }

    // Activate bus tracking using already-typed bus id
    void activateBusTracking(const std::string& busId) {
        if (!busTable || !transportGraph) {
            buildErrorOverlay("Error: Bus table not initialized!");
            return;
        }
        
        if (busId.length() == 0) {
            buildErrorOverlay("Error: Bus number cannot be empty!");
            return;
        }

        std::string key = Utils::toUpper(Utils::trim(busId));
        Bus* bus = (Bus*)busTable->search(key);
        if (!bus) {
            buildErrorOverlay("Error: Bus '" + busId + "' not found in the system!");
            return;
        }
        
        // Check if already tracked
        if (findTrackedBusIndex(busId) >= 0) {
            buildErrorOverlay("Bus '" + busId + "' is already being tracked!");
            return;
        }
        
        // Add bus to tracking
        if (!addBusToTracking(bus)) {
            buildErrorOverlay("Error: Failed to add bus '" + busId + "' to tracking!");
            return;
        }
        
        // Show bus information
        string* lines = new string[5];
        lines[0] = "=== Bus Information ===";
        lines[1] = "Bus Number: " + bus->busNo;
        lines[2] = "Company: " + bus->company;
        lines[3] = "Current Stop: " + bus->currentStop;
        
        // Build route string
        string routeStr = "Route: ";
        if (bus->route && !bus->route->isEmpty()) {
            StringNode* node = bus->route->getHead();
            bool first = true;
            while (node) {
                if (!first) routeStr += " -> ";
                routeStr += node->data;
                first = false;
                node = node->next;
            }
        } else {
            routeStr += "No route defined.";
        }
        lines[4] = routeStr;
        
        setOverlay("Bus Tracking", lines, 5, OVERLAY_SEARCH_RESULT);
        delete[] lines;

        if (trackedBusesCount > 0) {
            state = TRACKING_BUS;
        }
    }

    // Activate tracking for all buses
    void activateAllBusesTracking() {
        if (!busTable || !transportGraph) {
            buildErrorOverlay("Error: Bus table not initialized!");
            return;
        }

        showAllBuses = true;
        
        // Clear existing tracking
        for (int i = 0; i < trackedBusesCount; i++) {
            if (trackedBuses[i].routeVertices) {
                delete[] trackedBuses[i].routeVertices;
                trackedBuses[i].routeVertices = nullptr;
            }
        }
        trackedBusesCount = 0;

        // Get all buses from the hash table
        int busTableSize = busTable->getSize();
        if (busTableSize == 0) {
            buildErrorOverlay("No buses found in the system!");
            showAllBuses = false;
            return;
        }

        // Allocate array to hold all bus pointers
        void** allBuses = new void*[busTableSize];
        int actualCount = 0;
        busTable->getAllValues(allBuses, actualCount);

        // Clamp actualCount to allocated array size
        if (actualCount > busTableSize) actualCount = busTableSize;
        if (actualCount < 0) actualCount = 0;

        int addedCount = 0;
        for (int i = 0; i < actualCount && i < busTableSize; i++) {
            if (!allBuses[i]) continue; // Skip null pointers
            Bus* bus = (Bus*)allBuses[i];
            if (bus && addBusToTracking(bus)) {
                addedCount++;
            }
        }

        delete[] allBuses;

        if (addedCount > 0) {
            string* lines = new string[3];
            lines[0] = "=== All Buses Tracking ===";
            lines[1] = "Tracking " + std::to_string(addedCount) + " buses";
            lines[2] = "All tracked buses are now visible on the map.";
            setOverlay("All Buses Tracking", lines, 3, OVERLAY_SEARCH_RESULT);
            delete[] lines;
            state = TRACKING_BUS;
        } else {
            buildErrorOverlay("No buses found to track!");
            showAllBuses = false;
        }
    }

    // ------------------------------------------------------------------
    // Search helpers using module hash tables, feeding overlay content
    // ------------------------------------------------------------------
    void activateMedicineSearch(const std::string& medicineName) {
        if (!medModule) {
            buildErrorOverlay("Error: Medical module not available!");
            return;
        }
        HashTable* table = medModule->getPharmacyTable();
        if (!table) {
            buildErrorOverlay("Error: Pharmacy table not initialized!");
            return;
        }
        
        if (medicineName.length() == 0) {
            buildErrorOverlay("Error: Medicine name cannot be empty!");
            return;
        }
        
        std::string key = Utils::toUpper(medicineName);
        Pharmacy* pharm = (Pharmacy*)table->search(key);
        if (!pharm) {
            buildErrorOverlay("Error: Medicine '" + medicineName + "' not found in any pharmacy!");
            return;
        }

        // Match exact output format from text-based system
        string* lines = new string[6];
        lines[0] = "=== Medicine Found ===";
        lines[1] = "Medicine: " + pharm->medicineName;
        lines[2] = "Formula: " + pharm->formula;
        lines[3] = "Pharmacy: " + pharm->name;
        lines[4] = "Sector: " + pharm->sector;
        {
            std::ostringstream oss;
            oss << "Price: Rs. " << pharm->price;
            lines[5] = oss.str();
        }
        
        // Get medicine image path
        string* imagePaths = new string[1];
        imagePaths[0] = getMedicineImagePath(pharm->medicineName);

        setOverlay("Medicine Search Result", lines, 6, OVERLAY_SEARCH_RESULT, 3, imagePaths, 1);
        delete[] lines;
        delete[] imagePaths;
    }

    void activateProductSearch(const std::string& productName) {
        if (!commModule) {
            buildErrorOverlay("Error: Commercial module not available!");
            return;
        }
        HashTable* table = commModule->getProductTable();
        if (!table) {
            buildErrorOverlay("Error: Product table not initialized!");
            return;
        }
        
        if (productName.length() == 0) {
            buildErrorOverlay("Error: Product name cannot be empty!");
            return;
        }
        
        std::string key = Utils::toUpper(productName);
        Product* product = (Product*)table->search(key);
        if (!product) {
            buildErrorOverlay("Error: Product '" + productName + "' not found in any mall!");
            return;
        }

        // Match exact output format from text-based system
        int linesCount = 4;
        if (product->mall) linesCount += 2;
        string* lines = new string[linesCount];
        int idx = 0;
        lines[idx++] = "=== Product Found ===";
        lines[idx++] = "Product: " + product->name;
        lines[idx++] = "Category: " + product->category;
        {
            std::ostringstream oss;
            oss << "Price: Rs. " << product->price;
            lines[idx++] = oss.str();
        }
        if (product->mall) {
            lines[idx++] = "Mall: " + product->mall->name;
            lines[idx++] = "Location: " + product->mall->location + " (" + product->mall->sector + ")";
        }

        setOverlay("Product Search Result", lines, linesCount, OVERLAY_SEARCH_RESULT);
        delete[] lines;
    }

    void activateCitizenSearch(const std::string& cnicInput) {
        if (!popModule) {
            buildErrorOverlay("Error: Population module not available!");
            return;
        }
        HashTable* table = popModule->getCitizenTable();
        if (!table) {
            buildErrorOverlay("Error: Citizen table not initialized!");
            return;
        }
        if (cnicInput.length() == 0) {
            buildErrorOverlay("Error: CNIC cannot be empty!");
            return;
        }
        std::string key = Utils::toUpper(cnicInput);
        Citizen* citizen = (Citizen*)table->search(key);
        if (!citizen) {
            buildErrorOverlay("Error: Citizen with CNIC '" + cnicInput + "' not found in the system!");
            return;
        }

        // Create ID card-style display with reordered fields
        // Format: NAME, CNIC, AGE, OCCUPATION, ADDRESS
        string* lines = new string[6];
        int linesCount = 6;
        int idx = 0;
        lines[idx++] = "=== IDENTITY CARD ===";
        lines[idx++] = "NAME:" + citizen->name;  // Separated for grid alignment
        lines[idx++] = "CNIC:" + citizen->cnic;
        {
            std::ostringstream oss;
            oss << "AGE:" << citizen->age;
            lines[idx++] = oss.str();
        }
        lines[idx++] = "OCCUPATION:" + citizen->occupation;
        // Combine address fields into single line
        std::string address = citizen->sector + ", " + citizen->street + ", " + citizen->houseNo;
        lines[idx++] = "ADDRESS:" + address;

        setOverlay("Citizen Search Result", lines, linesCount, OVERLAY_SEARCH_RESULT, 1);
        delete[] lines;
    }
    
    // Activate emergency hospital recommendation (matching MedicalModule::emergency())
    void activateEmergencyHospital() {
        if (!medModule) {
            buildErrorOverlay("Error: Medical module not available!");
            return;
        }
        
        HospitalMaxHeap* heap = medModule->getHeap();
        if (!heap) {
            buildErrorOverlay("Error: Hospital heap not initialized!");
            return;
        }
        
        if (heap->isEmpty()) {
            buildErrorOverlay("Error: No hospitals available in the system!");
            return;
        }
        
        HospitalHeapNode hospital = heap->peekMax();
        
        if (hospital.emergencyBeds == 0) {
            buildErrorOverlay("Warning: No hospitals with available emergency beds!");
            return;
        }
        
        // Match exact output format from text-based system
        string* lines = new string[5];
        lines[0] = "=== Emergency Hospital Recommendation ===";
        lines[1] = "Recommended Hospital: " + hospital.name;
        lines[2] = "Sector: " + hospital.sector;
        {
            std::ostringstream oss;
            oss << "Available Emergency Beds: " << hospital.emergencyBeds;
            lines[3] = oss.str();
        }
        lines[4] = "Specialization: " + hospital.specialization;
        
        setOverlay("Emergency Hospital", lines, 5, OVERLAY_SEARCH_RESULT);
        delete[] lines;
    }

    // ---------------------------------------------------------------------
    // Per-frame update
    // ---------------------------------------------------------------------
    /**
     * [FUNCTION PURPOSE]
     * Updates all game state including animations, bus movement, and UI transitions.
     * Called every frame with delta time for frame-rate independent updates.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V + B) where V is vertices, B is tracked buses
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [PARAMETERS]
     * dt: Delta time in seconds since last frame
     * 
     * [ALGORITHM LOGIC]
     * Updates sidebar animation, bus positions along routes, path animations,
     * overlay transitions, and visualization pulse effects. Uses linear interpolation
     * for smooth movement between waypoints.
     */
    void update(float dt) {
        float winWidth = static_cast<float>(window->getSize().x);
        float sidebarWidth = winWidth * sidebarWidthFraction;
        float targetOffset = sidebarVisible ? 0.f : sidebarWidth;
        float speed = 5.0f * winWidth;
        if (sidebarCurrentOffset < targetOffset) {
            sidebarCurrentOffset += speed * dt;
            if (sidebarCurrentOffset > targetOffset) sidebarCurrentOffset = targetOffset;
        } else if (sidebarCurrentOffset > targetOffset) {
            sidebarCurrentOffset -= speed * dt;
            if (sidebarCurrentOffset < targetOffset) sidebarCurrentOffset = targetOffset;
        }

        // Handle text-input driven state machine
        std::string submittedText;
        if (inputMode == INPUT_PATH_SOURCE) {
            if (pathSourceInput.consumeSubmitted(submittedText)) {
                pendingSource = submittedText;
                inputMode = INPUT_PATH_DEST;
                pathDestInput.setActive(true);
            }
        } else if (inputMode == INPUT_PATH_DEST) {
            if (pathDestInput.consumeSubmitted(submittedText)) {
                activateShortestPath(pendingSource, submittedText);
                inputMode = INPUT_NONE;
            }
        } else if (inputMode == INPUT_BUS_ID) {
            if (busIdInput.consumeSubmitted(submittedText)) {
                activateBusTracking(submittedText);
                inputMode = INPUT_NONE;
            }
        } else if (inputMode == INPUT_MEDICINE_NAME) {
            if (busIdInput.consumeSubmitted(submittedText)) {
                activateMedicineSearch(submittedText);
                inputMode = INPUT_NONE;
            }
        } else if (inputMode == INPUT_PRODUCT_NAME) {
            if (busIdInput.consumeSubmitted(submittedText)) {
                activateProductSearch(submittedText);
                inputMode = INPUT_NONE;
            }
        } else if (inputMode == INPUT_CITIZEN_CNIC) {
            if (busIdInput.consumeSubmitted(submittedText)) {
                activateCitizenSearch(submittedText);
                inputMode = INPUT_NONE;
            }
        } else if (inputMode == INPUT_EMERGENCY_LOCATION) {
            if (busIdInput.consumeSubmitted(submittedText)) {
                activateEmergencyRouting(submittedText);
                inputMode = INPUT_NONE;
            }
        } else if (inputMode == INPUT_RESPONSE_TIME_LOCATION) {
            if (busIdInput.consumeSubmitted(submittedText)) {
                activateResponseTimeCalculator(submittedText);
                inputMode = INPUT_NONE;
            }
        } else if (inputMode == INPUT_LOCATION_NEAREST_MALL) {
            if (busIdInput.consumeSubmitted(submittedText)) {
                activateFindNearestMall(submittedText);
                inputMode = INPUT_NONE;
            }
        } else if (inputMode == INPUT_LOCATION_NEAREST_FACILITY) {
            if (busIdInput.consumeSubmitted(submittedText)) {
                activateFindNearestFacility(submittedText, "");
                inputMode = INPUT_NONE;
            }
        } else if (inputMode == INPUT_LOCATION_NEAREST_BUS) {
            if (busIdInput.consumeSubmitted(submittedText)) {
                activateFindNearestBus(submittedText);
                inputMode = INPUT_NONE;
            }
        }

        // Update bus animation for all tracked buses (independent of input mode)
        if (state == TRACKING_BUS && trackedBusesCount > 0) {
            for (int i = 0; i < trackedBusesCount; i++) {
                updateBus(trackedBuses[i], dt);
            }
        }
        
        // Update emergency route animation
        if (emergencyRoute.active) {
            updateEmergencyRoute(dt);
            emergencyRoute.pulseTime += dt;  // Update pulse animation
        }
        
        // Update pulsing marker animation
        if (pulsingMarker.active) {
            pulsingMarker.pulseTime += dt;
        }
        
        // Animate slide-over result panel
        if (overlayState != OVERLAY_NONE) {
            resultPanelTargetOffset = 400.f; // Panel width
        } else {
            resultPanelTargetOffset = 0.f;
        }
        
        float panelSpeed = 800.f; // Pixels per second
        if (resultPanelOffset < resultPanelTargetOffset) {
            resultPanelOffset += panelSpeed * dt;
            if (resultPanelOffset > resultPanelTargetOffset) resultPanelOffset = resultPanelTargetOffset;
        } else if (resultPanelOffset > resultPanelTargetOffset) {
            resultPanelOffset -= panelSpeed * dt;
            if (resultPanelOffset < resultPanelTargetOffset) resultPanelOffset = resultPanelTargetOffset;
        }
        
        // Update overlay animations (fade in/out and scale)
        if (overlayAnimating && overlayState != OVERLAY_NONE) {
            overlayAnimationTime += dt;
            float animDuration = 0.3f; // 300ms animation
            if (overlayAnimationTime < animDuration) {
                float t = overlayAnimationTime / animDuration;
                // Smooth ease-out curve
                t = 1.0f - (1.0f - t) * (1.0f - t);
                overlayAlpha = t;
                overlayScale = t;
            } else {
                overlayAlpha = 1.0f;
                overlayScale = 1.0f;
                overlayAnimating = false;
            }
        } else if (overlayState == OVERLAY_NONE) {
            overlayAlpha = 0.0f;
            overlayScale = 0.0f;
            overlayAnimationTime = 0.0f;
        }
        
        // Update visualization fade animations
        float fadeSpeed = 2.0f; // Fade speed per second
        if (heatmapEnabled) {
            heatmapAlpha = std::min(1.0f, heatmapAlpha + fadeSpeed * dt);
        } else {
            heatmapAlpha = std::max(0.0f, heatmapAlpha - fadeSpeed * dt);
        }
        
        if (trafficCongestionEnabled) {
            trafficAlpha = std::min(1.0f, trafficAlpha + fadeSpeed * dt);
        } else {
            trafficAlpha = std::max(0.0f, trafficAlpha - fadeSpeed * dt);
        }
        
        if (resourceAllocationEnabled) {
            resourceAlpha = std::min(1.0f, resourceAlpha + fadeSpeed * dt);
        } else {
            resourceAlpha = std::max(0.0f, resourceAlpha - fadeSpeed * dt);
        }
        
        if (routeEfficiencyEnabled) {
            routeAlpha = std::min(1.0f, routeAlpha + fadeSpeed * dt);
        } else {
            routeAlpha = std::max(0.0f, routeAlpha - fadeSpeed * dt);
        }
        
        if (serviceCoverageEnabled) {
            serviceAlpha = std::min(1.0f, serviceAlpha + fadeSpeed * dt);
        } else {
            serviceAlpha = std::max(0.0f, serviceAlpha - fadeSpeed * dt);
        }
        
        if (airportRailIntegrationEnabled) {
            airportAlpha = std::min(1.0f, airportAlpha + fadeSpeed * dt);
        } else {
            airportAlpha = std::max(0.0f, airportAlpha - fadeSpeed * dt);
        }
        
        // Update global pulse time for breathing effects
        visualizationPulseTime += dt * 2.0f; // 2 cycles per second
        if (visualizationPulseTime > 6.28318f) { // 2 * PI
            visualizationPulseTime -= 6.28318f;
        }
        
        // Update path animation progress with smooth easing
        if (state == SHOWING_PATH && activePathEdgesCount > 0) {
            // Smooth fade-in transition (0.0 to 1.0 over 0.5 seconds)
            pathFadeInProgress += dt * 2.0f;
            if (pathFadeInProgress > 1.0f) pathFadeInProgress = 1.0f;
            
            // Progressive path drawing with easing (ease-out cubic for smooth deceleration)
            pathAnimationProgress += dt * 0.8f; // Slightly faster initial animation
            if (pathAnimationProgress > 1.0f) pathAnimationProgress = 1.0f;
        } else {
            pathAnimationProgress = 0.0f;
            pathFadeInProgress = 0.0f;
        }
        
        // Update button hover animations
        for (int i = 0; i < buttonsCount && i < 100; i++) {
            if (i == hoveredButtonIndex) {
                buttonHoverAlpha[i] = std::min(1.0f, buttonHoverAlpha[i] + dt * 5.0f);
            } else {
                buttonHoverAlpha[i] = std::max(0.0f, buttonHoverAlpha[i] - dt * 5.0f);
            }
        }
    }

    void updateBus(BusVisual& busVisual, float dt) {
        if (!transportGraph || !nodeCoords) return;
        if (busVisual.routeVerticesCount < 2) return;

        float speed = 150.f; // world units per second

        int fromIndex = busVisual.routeVertices[busVisual.currentSegment];
        int toIndex = busVisual.routeVertices[busVisual.currentSegment + 1];

        if (fromIndex < 0 || fromIndex >= nodeCoordCount ||
            toIndex < 0 || toIndex >= nodeCoordCount ||
            !nodeCoords[fromIndex].hasCoord || !nodeCoords[toIndex].hasCoord) {
            return;
        }

        sf::Vector2f p0(nodeCoords[fromIndex].x, nodeCoords[fromIndex].y);
        sf::Vector2f p1(nodeCoords[toIndex].x, nodeCoords[toIndex].y);
        sf::Vector2f diff = p1 - p0;
        
        // Ensure orthogonal movement only (horizontal or vertical)
        // If movement is diagonal, constrain to horizontal or vertical based on larger component
        float absDx = std::abs(diff.x);
        float absDy = std::abs(diff.y);
        
        if (absDx > 0.1f && absDy > 0.1f) {
            // Diagonal movement detected - constrain to orthogonal
            if (absDx > absDy) {
                // Move horizontally only
                diff.y = 0.f;
                p1.y = p0.y;
            } else {
                // Move vertically only
                diff.x = 0.f;
                p1.x = p0.x;
            }
        }
        
        float segLength = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        if (segLength <= 1.0f) {
            advanceBusSegment(busVisual);
            return;
        }

        // Calculate target angle based on movement direction (now guaranteed orthogonal)
        float targetAngle = std::atan2(diff.y, diff.x) * 180.f / 3.14159265f;
        
        // Ensure angle is orthogonal (0, 90, 180, or 270 degrees)
        // Round to nearest orthogonal angle
        if (targetAngle >= -45.f && targetAngle < 45.f) {
            targetAngle = 0.f; // Right
        } else if (targetAngle >= 45.f && targetAngle < 135.f) {
            targetAngle = 90.f; // Down
        } else if (targetAngle >= 135.f || targetAngle < -135.f) {
            targetAngle = 180.f; // Left
        } else {
            targetAngle = 270.f; // Up
        }
        
        // Smooth rotation interpolation (lerp)
        float rotationSpeed = 360.f; // degrees per second
        float angleDiff = targetAngle - busVisual.currentAngle;
        
        // Normalize angle difference to [-180, 180]
        while (angleDiff > 180.f) angleDiff -= 360.f;
        while (angleDiff < -180.f) angleDiff += 360.f;
        
        // Lerp towards target angle
        float maxRotation = rotationSpeed * dt;
        if (std::abs(angleDiff) > maxRotation) {
            busVisual.currentAngle += (angleDiff > 0 ? maxRotation : -maxRotation);
        } else {
            busVisual.currentAngle = targetAngle;
        }
        
        // Normalize current angle to [0, 360)
        while (busVisual.currentAngle < 0.f) busVisual.currentAngle += 360.f;
        while (busVisual.currentAngle >= 360.f) busVisual.currentAngle -= 360.f;

        float segmentSpeedT = (speed * dt) / segLength;
        busVisual.t += segmentSpeedT;
        if (busVisual.t >= 1.0f) {
            busVisual.t = 0.0f;
            advanceBusSegment(busVisual);
        }
    }

    void advanceBusSegment(BusVisual& busVisual) {
        if (busVisual.routeVerticesCount == 0) return;

        busVisual.currentSegment++;
        if (busVisual.currentSegment >= busVisual.routeVerticesCount - 1) {
            // Loop the route - go back to start
            busVisual.currentSegment = 0;
            busVisual.t = 0.0f;
        }
        
        // Ensure we don't go backwards - validate segment
        if (busVisual.currentSegment >= 0 && busVisual.currentSegment < busVisual.routeVerticesCount - 1) {
            int fromIdx = busVisual.routeVertices[busVisual.currentSegment];
            int toIdx = busVisual.routeVertices[busVisual.currentSegment + 1];
            
            // Check if this is a valid forward segment (not going backwards)
            if (fromIdx == toIdx) {
                // Skip duplicate vertices
                advanceBusSegment(busVisual);
            }
        }
    }

    // ---------------------------------------------------------------------
    // Rendering
    // ---------------------------------------------------------------------
    void drawModal() {
        sf::Vector2u winSize = window->getSize();
        
        // Draw full-screen dark overlay (dimmer) to dim the map
        sf::RectangleShape overlay(sf::Vector2f(static_cast<float>(winSize.x), static_cast<float>(winSize.y)));
        overlay.setPosition(0.f, 0.f);
        overlay.setFillColor(sf::Color(0, 0, 0, 150)); // Alpha 150 as specified
        window->draw(overlay);
        
        // Draw centered panel with background for input boxes
        float panelWidth = 500.f;
        float panelHeight = 200.f;
        float panelX = (static_cast<float>(winSize.x) - panelWidth) / 2.f;
        float panelY = (static_cast<float>(winSize.y) - panelHeight) / 2.f;
        
        // Main window panel - Dark Grey fill with White Outline
        sf::RectangleShape panel(sf::Vector2f(panelWidth, panelHeight));
        panel.setPosition(panelX, panelY);
        panel.setFillColor(sf::Color(40, 45, 55, 250)); // Dark grey fill
        panel.setOutlineColor(sf::Color(255, 255, 255, 255)); // White outline
        panel.setOutlineThickness(2.f); // Thickness 2 as specified
        window->draw(panel);
        
        // Draw title bar header at top of window
        float headerHeight = 30.f;
        sf::RectangleShape header(sf::Vector2f(panelWidth, headerHeight));
        header.setPosition(panelX, panelY);
        header.setFillColor(sf::Color(60, 65, 75, 255)); // Slightly lighter for header
        header.setOutlineColor(sf::Color(255, 255, 255, 255));
        header.setOutlineThickness(2.f);
        window->draw(header);
        
        // Draw title text "SEARCH DATABASE" or appropriate title
        if (fontLoaded) {
            sf::Text titleText;
            titleText.setFont(uiFont);
            titleText.setCharacterSize(24);
            titleText.setFillColor(sf::Color::White);
            string titleStr = "SEARCH DATABASE";
            if (inputMode == INPUT_PATH_SOURCE || inputMode == INPUT_PATH_DEST) {
                titleStr = "SHORTEST PATH";
            } else if (inputMode == INPUT_BUS_ID) {
                titleStr = "TRACK BUS";
            } else if (inputMode == INPUT_MEDICINE_NAME) {
                titleStr = "FIND MEDICINE";
            } else if (inputMode == INPUT_PRODUCT_NAME) {
                titleStr = "FIND PRODUCT";
            } else if (inputMode == INPUT_CITIZEN_CNIC) {
                titleStr = "SEARCH CITIZEN";
            } else if (inputMode == INPUT_EMERGENCY_LOCATION) {
                titleStr = "EMERGENCY ROUTING";
            } else if (inputMode == INPUT_RESPONSE_TIME_LOCATION) {
                titleStr = "RESPONSE TIME CALCULATOR";
            }
            titleText.setString(titleStr);
            titleText.setPosition(panelX + 10.f, panelY + 6.f);
            window->draw(titleText);
        }
        
        // Draw labels inside the panel
        if (inputMode == INPUT_PATH_SOURCE || inputMode == INPUT_PATH_DEST) {
            float labelX = panelX + 20.f;
            float labelY1 = panelY + 30.f;
            float labelY2 = panelY + 80.f;
            
            sf::Text label1, label2;
            if (fontLoaded) {
                label1.setFont(uiFont);
                label2.setFont(uiFont);
            }
            label1.setCharacterSize(28);
            label1.setFillColor(sf::Color::White);
            label1.setString("Source Stop:");
            label1.setPosition(labelX, labelY1);
            
            label2.setCharacterSize(28);
            label2.setFillColor(sf::Color::White);
            label2.setString("Destination Stop:");
            label2.setPosition(labelX, labelY2);
            
            window->draw(label1);
            window->draw(label2);
        } else if (inputMode == INPUT_BUS_ID ||
                   inputMode == INPUT_MEDICINE_NAME ||
                   inputMode == INPUT_PRODUCT_NAME ||
                   inputMode == INPUT_CITIZEN_CNIC) {
            float labelX = panelX + 20.f;
            float labelY = panelY + 60.f;
            
            sf::Text label;
            if (fontLoaded) {
                label.setFont(uiFont);
            }
            label.setCharacterSize(28);
            label.setFillColor(sf::Color::White);
            if (inputMode == INPUT_BUS_ID) {
                label.setString("Bus ID:");
            } else if (inputMode == INPUT_MEDICINE_NAME) {
                label.setString("Medicine Name:");
            } else if (inputMode == INPUT_PRODUCT_NAME) {
                label.setString("Product Name:");
            } else if (inputMode == INPUT_CITIZEN_CNIC) {
                label.setString("Citizen CNIC:");
            }
            label.setPosition(labelX, labelY);
            window->draw(label);
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Main rendering function that draws all visual elements in correct order.
     * Uses layered rendering: backdrop, roads, buildings, vehicles, UI.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V + E + T) where V is vertices, E is edges, T is tiles
     * Space Complexity: O(1) - Only uses local drawing variables
     * 
     * [ALGORITHM LOGIC]
     * Sets up map view camera, then renders in layers:
     * 1. Backdrop/terrain
     * 2. Road grid (tile-based)
     * 3. Buildings and facilities
     * 4. Path visualizations
     * 5. Bus animations
     * 6. UI overlay (sidebar, input panels, overlays)
     * Uses SFML view system for camera transformation.
     */
    void render() {
        window->clear(sf::Color(10, 20, 30));

        sf::Vector2u winSize = window->getSize();
        float sidebarWidth = winSize.x * sidebarWidthFraction;

        window->setView(mapView);
        
        drawBackdrop();
        
        // Layer 1: Ground tiles (grass base layer only - paths drawn separately)
        drawGroundTiles();
        
        // Layer 2: Road tiles (tile-based road system with autotiling)
        drawRoadTiles();
        
        // Layer 3: Decorative elements (with collision detection) - drawn before buildings
        drawDecorativeElements();
        
        // Layer 4: Buildings and structures - drawn on top of ground and paths
        drawBuildingsAndStructures();
        
        // Layer 5: Active path overlay (if showing path) - drawn on top
        if (state == SHOWING_PATH && activePathEdgesCount > 0) {
            drawActivePathOverlay();
        }
        
        // Layer 6: Emergency route (if active) - drawn on top
        if (emergencyRoute.active) {
        drawEmergencyRoute();
        }
        
        // Layer 7: Bus and ambulance sprites - drawn on top of everything
        if (trackedBusesCount > 0) {
        drawBusSprite();
        }
        if (emergencyRoute.active) {
        drawAmbulanceSprite();
        }
        
        // Layer 8: Pulsing markers - drawn last (on top of everything)
        if (pulsingMarker.active) {
            drawPulsingMarker();
        }
        
        // Layer 9: Live visualizations (with fade animations)
        if (heatmapAlpha > 0.0f) {
            // Use a safer approach - rebuild data if needed and use minimal access
            drawHeatmapOverlaySafe();
        }
        if (trafficAlpha > 0.0f) {
            drawTrafficCongestion();
        }
        if (resourceAlpha > 0.0f) {
            drawResourceAllocation();
        }
        if (routeAlpha > 0.0f) {
            drawRouteEfficiency();
        }
        if (serviceAlpha > 0.0f) {
            drawServiceCoverage();
        }
        if (airportAlpha > 0.0f) {
            drawAirportRailIntegration();
        }

        // Reset to default view for UI overlay
        window->setView(window->getDefaultView());
        drawSidebar(sidebarWidth);

        // Draw zoom controls on the right side
        drawZoomControls();
        
        // Draw input fields outside sidebar (on the right side)
        if (inputMode != INPUT_NONE) {
            drawInputFieldsOutsideSidebar();
        }

        // Draw slide-over result panel (if overlay is active)
        if (overlayState != OVERLAY_NONE) {
        drawOverlayPanel();
        }
        
        // Draw tooltip LAST so it appears on top of everything (in default view)
        drawNodeTooltip();
        
        window->display();
    }
    
    // ---------------------------------------------------------------------
    // New Map Drawing System - Sprite-based Top-Down Village Style
    // ---------------------------------------------------------------------
    
    // Draw backdrop background
    void drawBackdrop() {
        if (!spriteBackdropLoaded) return;
        
        sf::Vector2f viewCenter = mapView.getCenter();
        sf::Vector2f viewSize = mapView.getSize();
        
        // Calculate world bounds (expand to cover entire map area)
        float worldMinX = -2000.f;
        float worldMinY = -2000.f;
        float worldMaxX = 5000.f;
        float worldMaxY = 5000.f;
        
        // If we have stops, use their bounds with generous padding
        if (stopGeosCount > 0) {
            for (int i = 0; i < stopGeosCount; i++) {
                if (stopGeos[i].x < worldMinX) worldMinX = stopGeos[i].x - 1000.f;
                if (stopGeos[i].x > worldMaxX) worldMaxX = stopGeos[i].x + 1000.f;
                if (stopGeos[i].y < worldMinY) worldMinY = stopGeos[i].y - 1000.f;
                if (stopGeos[i].y > worldMaxY) worldMaxY = stopGeos[i].y + 1000.f;
            }
        }
        
        // Calculate visible area with padding
        float startX = std::max(worldMinX, viewCenter.x - viewSize.x / 2.f - 500.f);
        float startY = std::max(worldMinY, viewCenter.y - viewSize.y / 2.f - 500.f);
        float endX = std::min(worldMaxX, viewCenter.x + viewSize.x / 2.f + 500.f);
        float endY = std::min(worldMaxY, viewCenter.y + viewSize.y / 2.f + 500.f);
        
        // Get backdrop texture size
        sf::Vector2u texSize = spriteBackdrop.getSize();
        if (texSize.x == 0 || texSize.y == 0) return;
        
        // Draw backdrop tiled to cover visible area
        float tileSizeX = static_cast<float>(texSize.x);
        float tileSizeY = static_cast<float>(texSize.y);
        
        float firstTileX = std::floor(startX / tileSizeX) * tileSizeX;
        float firstTileY = std::floor(startY / tileSizeY) * tileSizeY;
        
        for (float y = firstTileY; y <= endY; y += tileSizeY) {
            for (float x = firstTileX; x <= endX; x += tileSizeX) {
                sf::Sprite backdropSprite(spriteBackdrop);
                backdropSprite.setPosition(x, y);
                window->draw(backdropSprite);
            }
        }
    }
    
    // Draw ground tiles (grass and path tiles)
    void drawGroundTiles() {
        if (!transportGraph || !nodeCoords) return;
        
        sf::Vector2f viewCenter = mapView.getCenter();
        sf::Vector2f viewSize = mapView.getSize();
        
        // Use flexible world bounds based on actual stop positions
        // Calculate bounds from stops if available, otherwise use defaults
        float worldMinX = -1000.f;
        float worldMinY = -1000.f;
        float worldMaxX = 3000.f;
        float worldMaxY = 3000.f;
        
        // If we have stops, use their bounds with generous padding
        if (stopGeosCount > 0) {
            for (int i = 0; i < stopGeosCount; i++) {
                if (stopGeos[i].x < worldMinX) worldMinX = stopGeos[i].x - 500.f;
                if (stopGeos[i].x > worldMaxX) worldMaxX = stopGeos[i].x + 500.f;
                if (stopGeos[i].y < worldMinY) worldMinY = stopGeos[i].y - 500.f;
                if (stopGeos[i].y > worldMaxY) worldMaxY = stopGeos[i].y + 500.f;
            }
        }
        
        float startX = std::max(worldMinX, viewCenter.x - viewSize.x / 2.f - 200.f);
        float startY = std::max(worldMinY, viewCenter.y - viewSize.y / 2.f - 200.f);
        float endX = std::min(worldMaxX, viewCenter.x + viewSize.x / 2.f + 200.f);
        float endY = std::min(worldMaxY, viewCenter.y + viewSize.y / 2.f + 200.f);
        
        // Tile size (assuming 64x64 tiles)
        float tileSize = 64.f;
        
    }
    
    // Draw path tiles between two nodes
    void drawPathBetweenNodes(float x1, float y1, float x2, float y2) {
        // Validate coordinates first
        if (!isValidCoord(x1) || !isValidCoord(y1) || !isValidCoord(x2) || !isValidCoord(y2)) {
            return;
        }
        
        float dx = x2 - x1;
        float dy = y2 - y1;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist < 10.f || dist > 2000.f) return; // Sanity check
        
        // Try different path tile indices (ground tiles 40-56 might be path variations)
        int pathTileIndex = -1;
        for (int i = 40; i < 56; i++) {
            if (groundTilesLoaded[i]) {
                pathTileIndex = i;
                break;
            }
        }
        
        // If no path tiles found, use simple brown path
        if (pathTileIndex == -1) {
            drawPathLine(x1, y1, x2, y2);
            return;
        }
        
        // Use simple path line instead of rotated tiles to avoid vertex explosion
        // Rotated sprites can cause issues with invalid coordinates
        drawPathLine(x1, y1, x2, y2);
    }
    
    // Draw decorative elements from assets/sprites with collision detection
    void drawDecorativeElements() {
        if (!transportGraph || !nodeCoords) return;
        
        sf::Vector2f viewCenter = mapView.getCenter();
        sf::Vector2f viewSize = mapView.getSize();
        
        // Calculate map bounds from actual stop positions
        float mapMinX = 1e9f, mapMaxX = -1e9f;
        float mapMinY = 1e9f, mapMaxY = -1e9f;
        int n = transportGraph->getNumVertices();
        
        for (int i = 0; i < n && i < nodeCoordCount; i++) {
            if (!nodeCoords[i].hasCoord) continue;
            if (!isValidCoord(nodeCoords[i].x) || !isValidCoord(nodeCoords[i].y)) continue;
            
            if (nodeCoords[i].x < mapMinX) mapMinX = nodeCoords[i].x;
            if (nodeCoords[i].x > mapMaxX) mapMaxX = nodeCoords[i].x;
            if (nodeCoords[i].y < mapMinY) mapMinY = nodeCoords[i].y;
            if (nodeCoords[i].y > mapMaxY) mapMaxY = nodeCoords[i].y;
        }
        
        // Add padding for map bounds
        float padding = 400.f;
        mapMinX -= padding;
        mapMaxX += padding;
        mapMinY -= padding;
        mapMaxY += padding;
        
        // Ensure minimum size
        if (mapMaxX - mapMinX < 2000.f) {
            float centerX = (mapMinX + mapMaxX) / 2.f;
            mapMinX = centerX - 1000.f;
            mapMaxX = centerX + 1000.f;
        }
        if (mapMaxY - mapMinY < 2000.f) {
            float centerY = (mapMinY + mapMaxY) / 2.f;
            mapMinY = centerY - 1000.f;
            mapMaxY = centerY + 1000.f;
        }
        
        float startX = std::max(mapMinX, viewCenter.x - viewSize.x / 2.f - 200.f);
        float startY = std::max(mapMinY, viewCenter.y - viewSize.y / 2.f - 200.f);
        float endX = std::min(mapMaxX, viewCenter.x + viewSize.x / 2.f + 200.f);
        float endY = std::min(mapMaxY, viewCenter.y + viewSize.y / 2.f + 200.f);
        
        float mapWidth = mapMaxX - mapMinX;
        float mapHeight = mapMaxY - mapMinY;
        
        // Track placed decorative elements to avoid collisions
        struct DecorativePos {
            float x;
            float y;
        };
        DecorativePos* placedDecorations = new DecorativePos[500]; // Max 500 decorative elements
        int placedCount = 0;
        const int MAX_DECORATIONS = 500;
        
        // Helper function to check if position is far enough from all stops
        bool (*isFarFromStops)(float, float, float, int, int, NodeCoord*, CityRenderer*) = [](float x, float y, float minDist, int n, int nodeCoordCount, NodeCoord* nodeCoords, CityRenderer* self) -> bool {
            for (int j = 0; j < n && j < nodeCoordCount; j++) {
                if (!nodeCoords[j].hasCoord) continue;
                if (!self->isValidCoord(nodeCoords[j].x) || !self->isValidCoord(nodeCoords[j].y)) continue;
                float dx = x - nodeCoords[j].x;
                float dy = y - nodeCoords[j].y;
                if (std::sqrt(dx * dx + dy * dy) < minDist) {
                    return false;
                }
            }
            return true;
        };
        
        // Helper function to check if position is far enough from other decorative elements
        bool (*isFarFromDecorations)(float, float, float, int, DecorativePos*) = [](float x, float y, float minDist, int placedCount, DecorativePos* placedDecorations) -> bool {
            for (int j = 0; j < placedCount; j++) {
                float dx = x - placedDecorations[j].x;
                float dy = y - placedDecorations[j].y;
                if (std::sqrt(dx * dx + dy * dy) < minDist) {
                    return false;
                }
            }
            return true;
        };
        
        // Combined collision check
        bool (*isGoodPosition)(float, float, float, float, int, int, NodeCoord*, int, DecorativePos*, CityRenderer*, bool(*)(float, float, float, int, int, NodeCoord*, CityRenderer*), bool(*)(float, float, float, int, DecorativePos*)) = [](float x, float y, float minDistFromStops, float minDistFromDecorations, int n, int nodeCoordCount, NodeCoord* nodeCoords, int placedCount, DecorativePos* placedDecorations, CityRenderer* self, bool(*isFarFromStopsFunc)(float, float, float, int, int, NodeCoord*, CityRenderer*), bool(*isFarFromDecorationsFunc)(float, float, float, int, DecorativePos*)) -> bool {
            // Check if position is on a road - decorative elements should not be on roads
            if (self->isPositionOnRoad(x, y)) return false;
            
            // Check distance from stops
            if (!isFarFromStopsFunc(x, y, minDistFromStops, n, nodeCoordCount, nodeCoords, self)) return false;
            
            // Check distance from other decorations
            if (!isFarFromDecorationsFunc(x, y, minDistFromDecorations, placedCount, placedDecorations)) return false;
            
            return true;
        };
        
        // Helper to place a decorative element
        bool (*placeDecoration)(float, float, int&, int, DecorativePos*) = [](float x, float y, int& placedCount, int MAX_DECORATIONS, DecorativePos* placedDecorations) -> bool {
            if (placedCount >= MAX_DECORATIONS) return false;
            placedDecorations[placedCount].x = x;
            placedDecorations[placedCount].y = y;
            placedCount++;
            return true;
        };
        
        // Place decorative elements from assets/sprites with collision detection
        const int NUM_TREES = 15;
        const int NUM_ROCKS = 10;
        const int NUM_FLOWERS = 12;
        const int NUM_BENCHES = 5;
        const int NUM_LAMPS = 6;
        const int NUM_TRASHCANS = 4;
        const int NUM_CATS = 2;
        
        // Place trees (using Tree.png from sprites)
        for (int i = 0; i < NUM_TREES && placedCount < MAX_DECORATIONS; i++) {
            for (int attempt = 0; attempt < 20; attempt++) {
                int hashX = (i * 137 + attempt * 73) % 1000;
                int hashY = (i * 211 + attempt * 97) % 1000;
                float randX = static_cast<float>(hashX) / 1000.f;
                float randY = static_cast<float>(hashY) / 1000.f;
                float treeX = mapMinX + randX * mapWidth;
                float treeY = mapMinY + randY * mapHeight;
                
                if (treeX >= startX && treeX <= endX && treeY >= startY && treeY <= endY) {
                    if (isGoodPosition(treeX, treeY, 120.f, 80.f, n, nodeCoordCount, nodeCoords, placedCount, placedDecorations, this, isFarFromStops, isFarFromDecorations)) {
                        if (spriteTreeLoaded) {
                            sf::Sprite tree(spriteTree);
                            tree.setPosition(treeX, treeY);
                            sf::FloatRect bounds = tree.getLocalBounds();
                            tree.setOrigin(bounds.width / 2.f, bounds.height);
                            window->draw(tree);
                            placeDecoration(treeX, treeY, placedCount, MAX_DECORATIONS, placedDecorations);
                            break;
                        }
                    }
                }
            }
        }
        
        // Place rocks (using Rocks.png from sprites)
        for (int i = 0; i < NUM_ROCKS && placedCount < MAX_DECORATIONS; i++) {
            for (int attempt = 0; attempt < 20; attempt++) {
                int hashX = (i * 167 + attempt * 89) % 1000;
                int hashY = (i * 233 + attempt * 107) % 1000;
                float randX = static_cast<float>(hashX) / 1000.f;
                float randY = static_cast<float>(hashY) / 1000.f;
                float rockX = mapMinX + randX * mapWidth;
                float rockY = mapMinY + randY * mapHeight;
                
                if (rockX >= startX && rockX <= endX && rockY >= startY && rockY <= endY) {
                    if (isGoodPosition(rockX, rockY, 100.f, 60.f, n, nodeCoordCount, nodeCoords, placedCount, placedDecorations, this, isFarFromStops, isFarFromDecorations)) {
                        if (spriteRocksLoaded) {
                            sf::Sprite rock(spriteRocks);
                            rock.setPosition(rockX, rockY);
                            sf::FloatRect bounds = rock.getLocalBounds();
                            rock.setOrigin(bounds.width / 2.f, bounds.height);
                            window->draw(rock);
                            placeDecoration(rockX, rockY, placedCount, MAX_DECORATIONS, placedDecorations);
                            break;
                        }
                    }
                }
            }
        }
        
        // Place flowers (using Flowers.png from sprites)
        for (int i = 0; i < NUM_FLOWERS && placedCount < MAX_DECORATIONS; i++) {
            for (int attempt = 0; attempt < 20; attempt++) {
                int hashX = (i * 157 + attempt * 83) % 1000;
                int hashY = (i * 223 + attempt * 101) % 1000;
                float randX = static_cast<float>(hashX) / 1000.f;
                float randY = static_cast<float>(hashY) / 1000.f;
                float flowerX = mapMinX + randX * mapWidth;
                float flowerY = mapMinY + randY * mapHeight;
                
                if (flowerX >= startX && flowerX <= endX && flowerY >= startY && flowerY <= endY) {
                    if (isGoodPosition(flowerX, flowerY, 80.f, 50.f, n, nodeCoordCount, nodeCoords, placedCount, placedDecorations, this, isFarFromStops, isFarFromDecorations)) {
                        if (spriteFlowersLoaded) {
                            sf::Sprite flower(spriteFlowers);
                            flower.setPosition(flowerX, flowerY);
                            sf::FloatRect bounds = flower.getLocalBounds();
                            flower.setOrigin(bounds.width / 2.f, bounds.height);
                            window->draw(flower);
                            placeDecoration(flowerX, flowerY, placedCount, MAX_DECORATIONS, placedDecorations);
                            break;
                        }
                    }
                }
            }
        }
        
        // Place benches (using Bench.png from sprites)
        for (int i = 0; i < NUM_BENCHES && placedCount < MAX_DECORATIONS; i++) {
            for (int attempt = 0; attempt < 20; attempt++) {
                int hashX = (i * 179 + attempt * 113) % 1000;
                int hashY = (i * 241 + attempt * 127) % 1000;
                float randX = static_cast<float>(hashX) / 1000.f;
                float randY = static_cast<float>(hashY) / 1000.f;
                float benchX = mapMinX + randX * mapWidth;
                float benchY = mapMinY + randY * mapHeight;
                
                if (benchX >= startX && benchX <= endX && benchY >= startY && benchY <= endY) {
                    if (isGoodPosition(benchX, benchY, 100.f, 70.f, n, nodeCoordCount, nodeCoords, placedCount, placedDecorations, this, isFarFromStops, isFarFromDecorations)) {
                        if (spriteBenchLoaded) {
                            sf::Sprite bench(spriteBench);
                            bench.setPosition(benchX, benchY);
                            sf::FloatRect bounds = bench.getLocalBounds();
                            bench.setOrigin(bounds.width / 2.f, bounds.height);
                            window->draw(bench);
                            placeDecoration(benchX, benchY, placedCount, MAX_DECORATIONS, placedDecorations);
                            break;
                        }
                    }
                }
            }
        }
        
        // Place lamps (using Lamp.png from sprites)
        for (int i = 0; i < NUM_LAMPS && placedCount < MAX_DECORATIONS; i++) {
            for (int attempt = 0; attempt < 20; attempt++) {
                int hashX = (i * 193 + attempt * 131) % 1000;
                int hashY = (i * 251 + attempt * 139) % 1000;
                float randX = static_cast<float>(hashX) / 1000.f;
                float randY = static_cast<float>(hashY) / 1000.f;
                float lampX = mapMinX + randX * mapWidth;
                float lampY = mapMinY + randY * mapHeight;
                
                if (lampX >= startX && lampX <= endX && lampY >= startY && lampY <= endY) {
                    if (isGoodPosition(lampX, lampY, 90.f, 60.f, n, nodeCoordCount, nodeCoords, placedCount, placedDecorations, this, isFarFromStops, isFarFromDecorations)) {
                        if (spriteLampLoaded) {
                            sf::Sprite lamp(spriteLamp);
                            lamp.setPosition(lampX, lampY);
                            sf::FloatRect bounds = lamp.getLocalBounds();
                            lamp.setOrigin(bounds.width / 2.f, bounds.height);
                            window->draw(lamp);
                            placeDecoration(lampX, lampY, placedCount, MAX_DECORATIONS, placedDecorations);
                            break;
                        }
                    }
                }
            }
        }
        
        // Place trashcans (using Trashcan.png from sprites)
        for (int i = 0; i < NUM_TRASHCANS && placedCount < MAX_DECORATIONS; i++) {
            for (int attempt = 0; attempt < 20; attempt++) {
                int hashX = (i * 199 + attempt * 149) % 1000;
                int hashY = (i * 263 + attempt * 151) % 1000;
                float randX = static_cast<float>(hashX) / 1000.f;
                float randY = static_cast<float>(hashY) / 1000.f;
                float trashX = mapMinX + randX * mapWidth;
                float trashY = mapMinY + randY * mapHeight;
                
                if (trashX >= startX && trashX <= endX && trashY >= startY && trashY <= endY) {
                    if (isGoodPosition(trashX, trashY, 80.f, 50.f, n, nodeCoordCount, nodeCoords, placedCount, placedDecorations, this, isFarFromStops, isFarFromDecorations)) {
                        if (spriteTrashcanLoaded) {
                            sf::Sprite trashcan(spriteTrashcan);
                            trashcan.setPosition(trashX, trashY);
                            sf::FloatRect bounds = trashcan.getLocalBounds();
                            trashcan.setOrigin(bounds.width / 2.f, bounds.height);
                            window->draw(trashcan);
                            placeDecoration(trashX, trashY, placedCount, MAX_DECORATIONS, placedDecorations);
                            break;
                        }
                    }
                }
            }
        }
        
        // Place cats (using Cat.png from sprites)
        for (int i = 0; i < NUM_CATS && placedCount < MAX_DECORATIONS; i++) {
            for (int attempt = 0; attempt < 20; attempt++) {
                int hashX = (i * 191 + attempt * 167) % 1000;
                int hashY = (i * 277 + attempt * 173) % 1000;
                float randX = static_cast<float>(hashX) / 1000.f;
                float randY = static_cast<float>(hashY) / 1000.f;
                float catX = mapMinX + randX * mapWidth;
                float catY = mapMinY + randY * mapHeight;
                
                if (catX >= startX && catX <= endX && catY >= startY && catY <= endY) {
                    if (isGoodPosition(catX, catY, 90.f, 60.f, n, nodeCoordCount, nodeCoords, placedCount, placedDecorations, this, isFarFromStops, isFarFromDecorations)) {
                        if (spriteCatLoaded) {
                            sf::Sprite cat(spriteCat);
                            cat.setPosition(catX, catY);
                            sf::FloatRect bounds = cat.getLocalBounds();
                            cat.setOrigin(bounds.width / 2.f, bounds.height);
                            window->draw(cat);
                            placeDecoration(catX, catY, placedCount, MAX_DECORATIONS, placedDecorations);
                            break;
                        }
                    }
                }
            }
        }
        
        delete[] placedDecorations;
    }
    
    // Draw a tree at position
    void drawTreeAt(float x, float y, int sizeType) {
    }
    
    // Draw a rock at position
    void drawRockAt(float x, float y, int rockType) {
    }
    
    // Draw a bush at position
    void drawBushAt(float x, float y, int sizeType) {
    }
    
    // Check if a tile coordinate is on a road
    bool isTileOnRoad(int tileX, int tileY) const {
        if (!roadMap) return false;
        RoadTileType tile = getRoadTile(tileX, tileY);
        return (tile != ROAD_NONE);
    }
    
    // Check if a world position is on a road tile
    bool isPositionOnRoad(float worldX, float worldY) const {
        if (!roadMap) return false;
        int tileX = worldToTileX(worldX);
        int tileY = worldToTileY(worldY);
        return isTileOnRoad(tileX, tileY);
    }
    
    // Check if a tile is grass (not a road and within bounds)
    bool isTileGrass(int tileX, int tileY) const {
        if (!roadMap) return true; // If no road map, assume grass
        if (tileX < 0 || tileX >= mapWidth || tileY < 0 || tileY >= mapHeight) {
            return true; // Out of bounds, treat as grass
        }
        return !isTileOnRoad(tileX, tileY);
    }
    
    // Find adjacent grass tile for building placement (orthogonal only)
    // Returns true if a valid position was found, false otherwise
    // Priority: North, South, East, West (strictly orthogonal, no diagonals)
    bool findAdjacentGrassTile(int roadTileX, int roadTileY, int& buildingTileX, int& buildingTileY) {
        // Check neighbors in orthogonal directions only (no diagonals)
        // Strict adjacency rule: (x+1, y), (x-1, y), (x, y+1), (x, y-1)
        // Forbidden: (x+1, y+1), (x-1, y-1), etc.
        int offsets[4][2] = {
            {0, -1},  // North (y-1) - place building above road
            {0, 1},   // South (y+1) - place building below road
            {1, 0},   // East (x+1) - place building to the right of road
            {-1, 0}   // West (x-1) - place building to the left of road
        };
        
        // Try each orthogonal direction (strictly adjacent)
        for (int i = 0; i < 4; i++) {
            int testX = roadTileX + offsets[i][0];
            int testY = roadTileY + offsets[i][1];
            
            // Check if this tile is grass (not a road)
            if (isTileGrass(testX, testY)) {
                buildingTileX = testX;
                buildingTileY = testY;
                return true;
            }
        }
        
        // If all adjacent tiles are roads, try one tile further (still orthogonal)
        for (int i = 0; i < 4; i++) {
            int testX = roadTileX + offsets[i][0] * 2;
            int testY = roadTileY + offsets[i][1] * 2;
            
            if (isTileGrass(testX, testY)) {
                buildingTileX = testX;
                buildingTileY = testY;
                return true;
            }
        }
        
        return false; // Could not find adjacent grass tile
    }
    
    // Find building position adjacent to road (orthogonal placement only)
    void findBuildingPosition(float& x, float& y) {
        // Convert world coordinates to tile coordinates
        int roadTileX = worldToTileX(x);
        int roadTileY = worldToTileY(y);
        
        // Check if current position is on road
        if (!isTileOnRoad(roadTileX, roadTileY)) {
            // Already on grass, but verify it's not too close to road
            // If it's already good, keep it
            return;
        }
        
        // Find adjacent grass tile
        int buildingTileX, buildingTileY;
        if (findAdjacentGrassTile(roadTileX, roadTileY, buildingTileX, buildingTileY)) {
            // Convert back to world coordinates (center of tile)
            x = tileToWorldX(buildingTileX) + TILE_SIZE / 2.f;
            y = tileToWorldY(buildingTileY) + TILE_SIZE / 2.f;
        } else {
            // Fallback: offset by one tile in a random direction
            x = tileToWorldX(roadTileX + 1) + TILE_SIZE / 2.f;
            y = tileToWorldY(roadTileY + 1) + TILE_SIZE / 2.f;
        }
    }
    
    // Draw buildings and structures mapped to appropriate sprites
    void drawBuildingsAndStructures() {
        if (!transportGraph || !nodeCoords) return;
        
        int n = transportGraph->getNumVertices();
        for (int i = 0; i < n; i++) {
            if (!nodeCoords[i].hasCoord) continue;
            
            float x = nodeCoords[i].x;
            float y = nodeCoords[i].y;
            
            // Validate coordinates before drawing
            if (!isValidCoord(x) || !isValidCoord(y)) continue;
            
            // Find a position on adjacent grass tile (orthogonal placement only)
            // This ensures buildings are placed next to roads, not on them
            findBuildingPosition(x, y);
            
            // Final check: ensure building is not on a road
            if (isPositionOnRoad(x, y)) {
                // If still on road, skip this building
                continue;
            }
            
            string name = Utils::toUpper(transportGraph->getVertexName(i));
            
            // Map facilities to appropriate sprites with variety based on stop index
            // Use hash of name + index to create variety
            int buildingVariation = (i * 7 + name.length()) % 10;
            
            if (name.find("HOSPITAL") != string::npos ||
                name.find("CLINIC") != string::npos ||
                name.find("PIMS") != string::npos ||
                name.find("SHIFA") != string::npos) {
                // Hospitals -> Use specific sprites for known hospitals from assets/sprites/
                if (name.find("PIMS") != string::npos && spritePIMSHospitalLoaded) {
                    sf::Sprite hospital(spritePIMSHospital);
                        // Offset position to avoid overlap with other buildings
                    hospital.setPosition(x + 200.f, y);
                    sf::FloatRect bounds = hospital.getLocalBounds();
                    hospital.setOrigin(bounds.width / 2.f, bounds.height);
                    window->draw(hospital);
                }
            } else if (name.find("SCHOOL") != string::npos ||
                       name.find("COLLEGE") != string::npos ||
                       name.find("UNIVERSITY") != string::npos ||
                       name.find("BEACONHOUSE") != string::npos) {
                // Schools -> Use specific sprites for known schools from assets/sprites/
                if (name.find("BEACONHOUSE") != string::npos && spriteBeaconhouseLoaded) {
                    sf::Sprite school(spriteBeaconhouse);
                    school.setPosition(x, y);
                    sf::FloatRect bounds = school.getLocalBounds();
                    school.setOrigin(bounds.width / 2.f, bounds.height);
                    window->draw(school);
                }
            } else if (name.find("MALL") != string::npos ||
                       name.find("MARKET") != string::npos ||
                       name.find("CENTURUS") != string::npos ||
                       name.find("CENTAURUS") != string::npos ||
                       name.find("GIGA") != string::npos ||
                       name.find("SHOPPING") != string::npos ||
                       name.find("SUPER") != string::npos) {
                // Malls and Markets -> Use specific sprites for known locations from assets/sprites/
                if (name.find("CENTURUS") != string::npos || name.find("CENTAURUS") != string::npos) {
                    if (spriteCentaurusLoaded) {
                        sf::Sprite mall(spriteCentaurus);
                        mall.setPosition(x + 200.f, y - 200.f);
                        sf::FloatRect bounds = mall.getLocalBounds();
                        mall.setOrigin(bounds.width / 2.f, bounds.height);
                        window->draw(mall);
                    }
                } else if (name.find("F-6") != string::npos && name.find("SUPER") != string::npos) {
                    if (spriteF6SuperMarketLoaded) {
                        sf::Sprite market(spriteF6SuperMarket);
                            // Offset position to avoid overlap with other buildings
                        market.setPosition(x, y + 300.f);
                        sf::FloatRect bounds = market.getLocalBounds();
                        market.setOrigin(bounds.width / 2.f, bounds.height);
                        window->draw(market);
                    }
                }
            } else if (name.find("PARK") != string::npos ||
                       name.find("GARDEN") != string::npos ||
                       name.find("PLAYGROUND") != string::npos ||
                       name.find("LAKE VIEW") != string::npos ||
                       name.find("F-10") != string::npos ||
                       name.find("F-7") != string::npos ||
                       name.find("F-8") != string::npos ||
                       name.find("JINNAH") != string::npos ||
                       name.find("KECHARI") != string::npos ||
                       name.find("KACHERI") != string::npos) {
                // Parks -> Use specific sprites for known parks
                bool drawn = false;
                if (name.find("F-10") != string::npos && spriteF10ParkLoaded) {
                    sf::Sprite park(spriteF10Park);
                    park.setPosition(x, y-100.f);
                    sf::FloatRect bounds = park.getLocalBounds();
                    park.setOrigin(bounds.width / 2.f, bounds.height);
                    window->draw(park);
                    drawn = true;
                } else if (name.find("F-7") != string::npos && name.find("JINNAH") != string::npos && spriteF7JinnahLoaded) {
                    sf::Sprite park(spriteF7Jinnah);
                    // Offset position to avoid overlap with other buildings
                    park.setPosition(x - 300.f, y);
                    sf::FloatRect bounds = park.getLocalBounds();
                    park.setOrigin(bounds.width / 2.f, bounds.height);
                    window->draw(park);
                    drawn = true;
                } else if ((name.find("F-8") != string::npos || name.find("KECHARI") != string::npos || name.find("KACHERI") != string::npos) && spriteF8KechariLoaded) {
                    sf::Sprite park(spriteF8Kechari);
                    // Offset position to avoid overlap with other buildings
                    park.setPosition(x - 300.f, y);
                    sf::FloatRect bounds = park.getLocalBounds();
                    park.setOrigin(bounds.width / 2.f, bounds.height);
                    window->draw(park);
                    drawn = true;
                } else if (name.find("LAKE VIEW") != string::npos && spriteLakeViewParkLoaded) {
                    sf::Sprite park(spriteLakeViewPark);
                    // Offset position to avoid overlap with other buildings
                    park.setPosition(x + 300.f, y);
                    sf::FloatRect bounds = park.getLocalBounds();
                    park.setOrigin(bounds.width / 2.f, bounds.height);
                    window->draw(park);
                    drawn = true;
                }
            } else if (name.find("MOSQUE") != string::npos ||
                       name.find("FAISAL") != string::npos) {
                // Mosques -> Use specific sprite for Faisal Mosque from assets/sprites/
                if (name.find("FAISAL") != string::npos && spriteFaisalMosqueLoaded) {
                    sf::Sprite mosque(spriteFaisalMosque);
                        // Offset position to avoid overlap with other buildings
                    mosque.setPosition(x, y+300.f);
                    sf::FloatRect bounds = mosque.getLocalBounds();
                    mosque.setOrigin(bounds.width / 2.f, bounds.height);
                    window->draw(mosque);
                }
            } else if (name.find("G-10") != string::npos && name.find("MARKAZ") != string::npos) {
                // G-10 Markaz from assets/sprites/
                if (spriteG10MarkazLoaded) {
                    sf::Sprite markaz(spriteG10Markaz);
                    markaz.setPosition(x, y-100.f);
                    sf::FloatRect bounds = markaz.getLocalBounds();
                    markaz.setOrigin(bounds.width / 2.f, bounds.height);
                    window->draw(markaz);
                }
            } else if (name.find("G-9") != string::npos && (name.find("ADDA") != string::npos || name.find("BUS") != string::npos)) {
                // G-9 Bus Adda from assets/sprites/
                if (spriteG9AddaLoaded) {
                    sf::Sprite adda(spriteG9Adda);
                    adda.setPosition(x, y-100.f);
                    sf::FloatRect bounds = adda.getLocalBounds();
                    adda.setOrigin(bounds.width / 2.f, bounds.height);
                    window->draw(adda);
                }
            } else if (name.find("BLUE AREA") != string::npos) {
                // Blue Area from assets/sprites/
                if (spriteBlueAreaLoaded) {
                    sf::Sprite area(spriteBlueArea);
                    area.setPosition(x + 200.f, y + 400.f);
                    sf::FloatRect bounds = area.getLocalBounds();
                    area.setOrigin(bounds.width / 2.f, bounds.height);
                    window->draw(area);
                }
            } else if (name.find("STATION") != string::npos ||
                       name.find("TERMINAL") != string::npos ||
                       name.find("DEPOT") != string::npos) {
                // Transport stations: no sprites available
            } else {
                // Default residential: no sprites available
            }
        }
        
        // Draw malls and facilities from CSV data
        drawMallsFromCSV();
        drawFacilitiesFromCSV();
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Renders mall icons from CSV data by matching mall locations to graph vertices.
     * Draws blue rectangular icons with "M" labels at matching stop coordinates.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(M * V) where M is number of malls, V is number of vertices
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [ALGORITHM LOGIC]
     * Parses malls.csv, extracts location names, then searches graph vertices for
     * substring matches. Uses case-insensitive fuzzy matching to handle name variations.
     */
    void drawMallsFromCSV() {
        if (!commModule || !transportGraph || !nodeCoords) return;
        
        std::ifstream file("SmartCity_dataset/malls.csv");
        if (!file.is_open()) return;
        
        std::string line;
        if (!std::getline(file, line)) { // Skip header
            file.close();
            return;
        }
        
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            string fields[4];
            int parsed = Utils::parseCSVLine(line, fields, 4);
            if (parsed < 3) continue;
            
            string mallName = fields[1];
            string location = fields[2];
            
            // Find matching stop by location name
            int n = transportGraph->getNumVertices();
            for (int i = 0; i < n && i < nodeCoordCount; i++) {
                if (!nodeCoords[i].hasCoord) continue;
                
                string stopName = Utils::toUpper(transportGraph->getVertexName(i));
                string locationUpper = Utils::toUpper(location);
                string mallNameUpper = Utils::toUpper(mallName);
                
                // Check if location matches stop name or if mall name appears in stop name
                if (stopName.find(locationUpper) != string::npos || 
                    locationUpper.find(stopName) != string::npos ||
                    stopName.find(mallNameUpper) != string::npos) {
                    
                    float x = nodeCoords[i].x;
                    float y = nodeCoords[i].y;
                    
                    if (!isValidCoord(x) || !isValidCoord(y)) continue;
                    
                    // Render mall icon: blue rectangle with "M" label, offset to avoid overlap
                    sf::RectangleShape mallIcon(sf::Vector2f(40.f, 40.f));
                    mallIcon.setOrigin(20.f, 20.f);
                    mallIcon.setPosition(x + 150.f, y - 150.f);
                    mallIcon.setFillColor(sf::Color(80, 120, 200, 220));
                    mallIcon.setOutlineColor(sf::Color(100, 150, 255, 255));
                    mallIcon.setOutlineThickness(2.f);
                    window->draw(mallIcon);
                    
                    // Draw "M" label centered on icon
                    if (fontLoaded) {
                        sf::Text label("M", uiFont, 20);
                        label.setFillColor(sf::Color::White);
                        label.setPosition(x + 150.f - 8.f, y - 150.f - 12.f);
                        window->draw(label);
                    }
                    break;
                }
            }
        }
        file.close();
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Renders public facility icons from CSV data by matching facility locations to graph vertices.
     * Draws colored circular icons with "F" labels, color-coded by facility type.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(F * V) where F is number of facilities, V is number of vertices
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [ALGORITHM LOGIC]
     * Parses facilities.csv, extracts location and type, searches graph vertices for matches.
     * Color coding: green for parks, orange for mosques, purple for libraries, blue for others.
     */
    void drawFacilitiesFromCSV() {
        if (!pubModule || !transportGraph || !nodeCoords) return;
        
        std::ifstream file("SmartCity_dataset/facilities.csv");
        if (!file.is_open()) return;
        
        std::string line;
        if (!std::getline(file, line)) { // Skip header
            file.close();
            return;
        }
        
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            string fields[5];
            int parsed = Utils::parseCSVLine(line, fields, 5);
            if (parsed < 4) continue;
            
            string facilityName = fields[1];
            string facilityType = fields[2];
            string location = fields[3];
            
            // Find matching stop by location name
            int n = transportGraph->getNumVertices();
            for (int i = 0; i < n && i < nodeCoordCount; i++) {
                if (!nodeCoords[i].hasCoord) continue;
                
                string stopName = Utils::toUpper(transportGraph->getVertexName(i));
                string locationUpper = Utils::toUpper(location);
                string facilityNameUpper = Utils::toUpper(facilityName);
                
                // Check if location matches stop name
                if (stopName.find(locationUpper) != string::npos || 
                    locationUpper.find(stopName) != string::npos ||
                    stopName.find(facilityNameUpper) != string::npos) {
                    
                    float x = nodeCoords[i].x;
                    float y = nodeCoords[i].y;
                    
                    if (!isValidCoord(x) || !isValidCoord(y)) continue;
                    
                    // Determine icon color based on facility type for visual categorization
                    sf::Color facilityColor;
                    string typeUpper = Utils::toUpper(facilityType);
                    if (typeUpper.find("PARK") != string::npos) {
                        facilityColor = sf::Color(50, 200, 50, 220);
                    } else if (typeUpper.find("MOSQUE") != string::npos) {
                        facilityColor = sf::Color(200, 150, 50, 220);
                    } else if (typeUpper.find("LIBRARY") != string::npos) {
                        facilityColor = sf::Color(150, 100, 200, 220);
                    } else {
                        facilityColor = sf::Color(100, 150, 200, 220);
                    }
                    
                    // Render facility icon: colored circle with "F" label, offset to avoid overlap
                    sf::CircleShape facilityIcon(20.f);
                    facilityIcon.setOrigin(20.f, 20.f);
                    facilityIcon.setPosition(x - 150.f, y - 150.f);
                    facilityIcon.setFillColor(facilityColor);
                    facilityIcon.setOutlineColor(sf::Color(255, 255, 255, 255));
                    facilityIcon.setOutlineThickness(2.f);
                    window->draw(facilityIcon);
                    
                    // Draw "F" label centered on icon
                    if (fontLoaded) {
                        sf::Text label("F", uiFont, 18);
                        label.setFillColor(sf::Color::White);
                        label.setPosition(x - 150.f - 6.f, y - 150.f - 11.f);
                        window->draw(label);
                    }
                    break;
                }
            }
        }
        file.close();
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Draws visual road lines between all connected graph vertices to show transport network.
     * Uses bidirectional edge filtering to avoid drawing duplicate edges.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V + E) - Iterates through all vertices and their adjacency lists
     * Space Complexity: O(1) - Only uses local drawing variables
     * 
     * [ALGORITHM LOGIC]
     * For each vertex, traverses adjacency list and draws line to connected vertices.
     * Only draws when i < j to prevent duplicate rendering of bidirectional edges.
     * Validates coordinates and skips invalid or out-of-bounds connections.
     */
    void drawPathConnections() {
        if (!transportGraph || !nodeCoords) return;
        
        int n = transportGraph->getNumVertices();
        
        // Use a set to track drawn edges to avoid duplicates (since graph is bidirectional)
        // We'll use a simple approach: only draw when i < j to avoid duplicates
        // But also ensure we check all vertices properly
        
        for (int i = 0; i < n; i++) {
            // Check if vertex i has valid coordinates
            if (i >= nodeCoordCount) continue;
            if (!nodeCoords[i].hasCoord) continue;
            if (!isValidCoord(nodeCoords[i].x) || !isValidCoord(nodeCoords[i].y)) continue;
            
            GraphNode* adj = transportGraph->adjList[i];
            while (adj) {
                int j = adj->vertex;
                
                // Validate destination vertex
                if (j < 0 || j >= n) {
                    adj = adj->next;
                    continue;
                }
                
                // Only draw once per edge pair (i < j to avoid duplicates)
                if (i < j) {
                    // Check if destination has valid coordinates
                    if (j < nodeCoordCount && nodeCoords[j].hasCoord) {
                        if (isValidCoord(nodeCoords[j].x) && isValidCoord(nodeCoords[j].y)) {
                            // Draw path line between nodes
                            float x1 = nodeCoords[i].x;
                            float y1 = nodeCoords[i].y;
                            float x2 = nodeCoords[j].x;
                            float y2 = nodeCoords[j].y;
                            
                            // Check if we should draw a bridge (if path crosses a certain distance threshold)
                            float dx = x2 - x1;
                            float dy = y2 - y1;
                            float dist = std::sqrt(dx * dx + dy * dy);
                            
                            // Skip if distance is too small or invalid
                            if (dist < 1.0f || dist > 10000.f) {
                                adj = adj->next;
                                continue;
                            }
                            
                            // Draw the path line
                            drawPathLine(x1, y1, x2, y2);
                        }
                    }
                }
                adj = adj->next;
            }
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Renders a single road line segment between two world coordinates.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Single line drawing operation
     * 
     * [PARAMETERS]
     * x1, y1: Source point world coordinates
     * x2, y2: Destination point world coordinates
     */
    void drawPathLine(float x1, float y1, float x2, float y2) {
        // Validate coordinates
        if (!isValidCoord(x1) || !isValidCoord(y1) || !isValidCoord(x2) || !isValidCoord(y2)) {
            return;
        }
        
        // No clamping needed - coordinates are already validated and can be in flexible range
        float dx = x2 - x1;
        float dy = y2 - y1;
        float length = std::sqrt(dx * dx + dy * dy);
        if (length < 5.f || length > 50000.f) return; // Sanity check (allow longer paths for flexible map)
        
        float angle = std::atan2(dy, dx) * 180.f / 3.14159265f;
        float pathWidth = 32.f;
        
        // Draw path as a brown rectangle (dirt path)
        sf::RectangleShape path(sf::Vector2f(length, pathWidth));
        path.setPosition(x1, y1);
        path.setOrigin(0.f, pathWidth / 2.f);
        path.setRotation(angle);
        path.setFillColor(sf::Color(139, 90, 43)); // Brown dirt color
        path.setOutlineColor(sf::Color(101, 67, 33));
        path.setOutlineThickness(2.f);
        window->draw(path);
    }
    
    // Helper function for smooth easing (ease-out cubic)
    float easeOutCubic(float t) {
        float t1 = t - 1.0f;
        return t1 * t1 * t1 + 1.0f;
    }
    
    // Helper function for smooth easing (ease-in-out cubic)
    float easeInOutCubic(float t) {
        return t < 0.5f ? 4.0f * t * t * t : 1.0f - std::pow(-2.0f * t + 2.0f, 3.0f) / 2.0f;
    }
    
    // Draw active path overlay (enhanced neon path visualization with animations)
    void drawActivePathOverlay() {
        if (state != SHOWING_PATH || activePathEdgesCount == 0) return;
        if (!transportGraph || !nodeCoords) return;

        float t = pathPulseClock.getElapsedTime().asSeconds();
        
        // Multi-frequency pulsing for dynamic effect
        float pulsePhase1 = std::sin(t * 4.0f);
        float pulsePhase2 = std::cos(t * 6.0f);
        float pulsePhase3 = std::sin(t * 2.5f);
        float combinedPulse = (pulsePhase1 * 0.4f + pulsePhase2 * 0.3f + pulsePhase3 * 0.3f);
        
        // Apply fade-in transition
        float fadeAlpha = pathFadeInProgress;
        fadeAlpha = easeInOutCubic(fadeAlpha); // Smooth fade-in
        
        sf::Uint8 baseAlpha = static_cast<sf::Uint8>(220 * fadeAlpha);
        sf::Uint8 pulseAlpha = static_cast<sf::Uint8>(baseAlpha + 35.f * combinedPulse * fadeAlpha);
        sf::Uint8 glowAlpha = static_cast<sf::Uint8>(120 * fadeAlpha * (0.7f + 0.3f * combinedPulse));

        sf::RenderStates neonStates;
        neonStates.blendMode = sf::BlendAdd;

        // Calculate total path length for progressive animation
        float totalPathLength = 0.0f;
        float* segmentLengths = new float[activePathEdgesCount];
        sf::Vector2f* segmentStarts = new sf::Vector2f[activePathEdgesCount];
        sf::Vector2f* segmentEnds = new sf::Vector2f[activePathEdgesCount];
        
        for (int i = 0; i < activePathEdgesCount; i++) {
            int from = activePathEdges[i].from;
            int to = activePathEdges[i].to;
            if (from >= 0 && from < nodeCoordCount && to >= 0 && to < nodeCoordCount &&
                nodeCoords[from].hasCoord && nodeCoords[to].hasCoord) {
                sf::Vector2f a(nodeCoords[from].x, nodeCoords[from].y);
                sf::Vector2f b(nodeCoords[to].x, nodeCoords[to].y);
                segmentStarts[i] = a;
                segmentEnds[i] = b;
                sf::Vector2f diff = b - a;
                float length = std::sqrt(diff.x * diff.x + diff.y * diff.y);
                segmentLengths[i] = length;
                totalPathLength += length;
            } else {
                segmentLengths[i] = 0.0f;
            }
        }

        // Apply easing to animation progress for smooth deceleration
        float easedProgress = easeOutCubic(pathAnimationProgress);

        // Draw path with progressive animation and enhanced visuals
        float accumulatedLength = 0.0f;
        for (int i = 0; i < activePathEdgesCount; i++) {
            int from = activePathEdges[i].from;
            int to = activePathEdges[i].to;
            if (from < 0 || from >= nodeCoordCount ||
                to < 0 || to >= nodeCoordCount ||
                !nodeCoords[from].hasCoord || !nodeCoords[to].hasCoord ||
                segmentLengths[i] <= 1.0f) {
                continue;
            }
            
            sf::Vector2f a = segmentStarts[i];
            sf::Vector2f b = segmentEnds[i];
            sf::Vector2f diff = b - a;
            float length = segmentLengths[i];
            float angleDeg = std::atan2(diff.y, diff.x) * 180.f / 3.14159265f;

            // Calculate if this segment should be drawn (progressive animation)
            float segmentStartProgress = totalPathLength > 0 ? (accumulatedLength / totalPathLength) : 0.0f;
            float segmentEndProgress = totalPathLength > 0 ? ((accumulatedLength + length) / totalPathLength) : 1.0f;
            
            if (easedProgress >= segmentStartProgress) {
                // Calculate segment progress with easing
                float segmentProgress = 1.0f;
                if (easedProgress < segmentEndProgress) {
                    segmentProgress = (easedProgress - segmentStartProgress) / 
                                    (segmentEndProgress - segmentStartProgress);
                    segmentProgress = easeOutCubic(segmentProgress); // Smooth segment animation
                }
                
                float drawLength = length * segmentProgress;
                
                // Calculate gradient color based on position along path (cyan -> blue -> purple -> pink -> yellow)
                float pathPosition = (accumulatedLength + length * segmentProgress) / totalPathLength;
                sf::Color pathColor;
                if (pathPosition < 0.25f) {
                    // Cyan to Blue
                    float localT = pathPosition / 0.25f;
                    pathColor = sf::Color(
                        static_cast<sf::Uint8>(0 + (0 * localT)),
                        static_cast<sf::Uint8>(255 - (100 * localT)),
                        static_cast<sf::Uint8>(255 - (55 * localT)),
                        pulseAlpha
                    );
                } else if (pathPosition < 0.5f) {
                    // Blue to Purple
                    float localT = (pathPosition - 0.25f) / 0.25f;
                    pathColor = sf::Color(
                        static_cast<sf::Uint8>(0 + (128 * localT)),
                        static_cast<sf::Uint8>(155 - (55 * localT)),
                        static_cast<sf::Uint8>(200 - (100 * localT)),
                        pulseAlpha
                    );
                } else if (pathPosition < 0.75f) {
                    // Purple to Pink
                    float localT = (pathPosition - 0.5f) / 0.25f;
                    pathColor = sf::Color(
                        static_cast<sf::Uint8>(128 + (127 * localT)),
                        static_cast<sf::Uint8>(100 + (55 * localT)),
                        static_cast<sf::Uint8>(100 + (100 * localT)),
                        pulseAlpha
                    );
                } else {
                    // Pink to Yellow
                    float localT = (pathPosition - 0.75f) / 0.25f;
                    pathColor = sf::Color(
                        static_cast<sf::Uint8>(255),
                        static_cast<sf::Uint8>(155 + (100 * localT)),
                        static_cast<sf::Uint8>(200 - (200 * localT)),
                        pulseAlpha
                    );
                }
                
                // Draw outer glow layer (larger, more transparent)
                sf::RectangleShape glowOuter(sf::Vector2f(drawLength, 24.f));
                glowOuter.setOrigin(0.f, 12.f);
                glowOuter.setPosition(a);
                glowOuter.setRotation(angleDeg);
                sf::Color glowColor = pathColor;
                glowColor.a = glowAlpha;
                glowOuter.setFillColor(glowColor);
                window->draw(glowOuter, neonStates);
                
                // Draw middle glow layer
                sf::RectangleShape glowMiddle(sf::Vector2f(drawLength, 16.f));
                glowMiddle.setOrigin(0.f, 8.f);
                glowMiddle.setPosition(a);
                glowMiddle.setRotation(angleDeg);
                glowColor.a = static_cast<sf::Uint8>(glowAlpha * 1.3f);
                if (glowColor.a > 255) glowColor.a = 255;
                glowMiddle.setFillColor(glowColor);
                window->draw(glowMiddle, neonStates);
                
                // Draw main path line (thicker and more vibrant)
                sf::RectangleShape line(sf::Vector2f(drawLength, 12.f));
                line.setOrigin(0.f, 6.f);
                line.setPosition(a);
                line.setRotation(angleDeg);
                line.setFillColor(pathColor);
                line.setOutlineColor(sf::Color(pathColor.r, pathColor.g, pathColor.b, static_cast<sf::Uint8>(pathColor.a * 0.6f)));
                line.setOutlineThickness(1.5f);
                window->draw(line, neonStates);
                
                // Draw animated spark/particle effect moving along the path
                if (segmentProgress > 0.1f) {
                    float sparkPos = std::fmod(t * 0.8f + pathPosition, 1.0f);
                    if (sparkPos < segmentProgress && sparkPos > segmentProgress - 0.15f) {
                        float sparkLocalPos = (sparkPos - (segmentProgress - 0.15f)) / 0.15f;
                        float sparkDistance = drawLength * sparkLocalPos;
                        sf::Vector2f sparkPosWorld = a + (b - a) * (sparkDistance / length);
                        
                        // Draw spark as a bright circle
                        sf::CircleShape spark(8.f);
                        spark.setOrigin(8.f, 8.f);
                        spark.setPosition(sparkPosWorld);
                        spark.setFillColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(255 * fadeAlpha * (1.0f - sparkLocalPos))));
                        window->draw(spark, neonStates);
                        
                        // Draw spark glow
                        sf::CircleShape sparkGlow(16.f);
                        sparkGlow.setOrigin(16.f, 16.f);
                        sparkGlow.setPosition(sparkPosWorld);
                        sparkGlow.setFillColor(sf::Color(pathColor.r, pathColor.g, pathColor.b, static_cast<sf::Uint8>(100 * fadeAlpha * (1.0f - sparkLocalPos))));
                        window->draw(sparkGlow, neonStates);
                    }
                }
            }
            
            accumulatedLength += length;
        }
        
        // Draw animated node markers at path vertices (source, intermediate, and destination)
        if (easedProgress > 0.05f) {
            float nodePulse = std::sin(t * 3.0f) * 0.3f + 0.7f;
            float nodeAccumulatedLength = 0.0f;
            
            // Draw source node (always visible once animation starts)
            if (activePathEdgesCount > 0) {
                int sourceNode = activePathEdges[0].from;
                if (sourceNode >= 0 && sourceNode < nodeCoordCount && nodeCoords[sourceNode].hasCoord) {
                    sf::Vector2f nodePos(nodeCoords[sourceNode].x, nodeCoords[sourceNode].y);
                    float sourceIntensity = std::min(1.0f, easedProgress * 2.0f) * fadeAlpha;
                    
                    float markerSize = 14.f * nodePulse * sourceIntensity;
                    sf::CircleShape marker(markerSize);
                    marker.setOrigin(markerSize, markerSize);
                    marker.setPosition(nodePos);
                    marker.setFillColor(sf::Color(0, 255, 255, static_cast<sf::Uint8>(255 * sourceIntensity * nodePulse)));
                    marker.setOutlineColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(255 * sourceIntensity * nodePulse)));
                    marker.setOutlineThickness(3.f);
                    window->draw(marker);
                    
                    float glowSize = markerSize * 2.5f;
                    sf::CircleShape glowRing(glowSize);
                    glowRing.setOrigin(glowSize, glowSize);
                    glowRing.setPosition(nodePos);
                    glowRing.setFillColor(sf::Color(0, 255, 255, static_cast<sf::Uint8>(80 * sourceIntensity * nodePulse)));
                    window->draw(glowRing, neonStates);
                }
            }
            
            // Draw intermediate and destination nodes
            for (int i = 0; i < activePathEdgesCount; i++) {
                int to = activePathEdges[i].to;
                if (to < 0 || to >= nodeCoordCount || !nodeCoords[to].hasCoord) {
                    if (segmentLengths[i] > 0) {
                        nodeAccumulatedLength += segmentLengths[i];
                    }
                    continue;
                }
                
                float nodeProgress = totalPathLength > 0 ? (nodeAccumulatedLength / totalPathLength) : 0.0f;
                bool isDestination = (i == activePathEdgesCount - 1);
                
                // Show node when animation reaches it (with some anticipation)
                if (nodeProgress <= easedProgress + 0.2f && nodeProgress >= easedProgress - 0.1f) {
                    sf::Vector2f nodePos(nodeCoords[to].x, nodeCoords[to].y);
                    
                    // Calculate marker intensity based on how close animation is to this node
                    float nodeIntensity = 1.0f - std::abs(nodeProgress - easedProgress) / 0.2f;
                    if (nodeIntensity < 0.0f) nodeIntensity = 0.0f;
                    if (nodeIntensity > 1.0f) nodeIntensity = 1.0f;
                    
                    // Destination node is larger and more prominent
                    float baseMarkerSize = isDestination ? 16.f : 12.f;
                    float markerSize = baseMarkerSize * nodePulse * fadeAlpha * nodeIntensity;
                    
                    sf::CircleShape marker(markerSize);
                    marker.setOrigin(markerSize, markerSize);
                    marker.setPosition(nodePos);
                    
                    if (isDestination) {
                        // Destination: bright yellow/gold
                        marker.setFillColor(sf::Color(255, 215, 0, static_cast<sf::Uint8>(255 * fadeAlpha * nodePulse * nodeIntensity)));
                        marker.setOutlineColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(255 * fadeAlpha * nodePulse * nodeIntensity)));
                        marker.setOutlineThickness(3.f);
                    } else {
                        // Intermediate: cyan/blue
                        marker.setFillColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(200 * fadeAlpha * nodePulse * nodeIntensity)));
                        marker.setOutlineColor(sf::Color(0, 200, 255, static_cast<sf::Uint8>(255 * fadeAlpha * nodePulse * nodeIntensity)));
                        marker.setOutlineThickness(2.f);
                    }
                    window->draw(marker);
                    
                    // Draw outer glow ring
                    float glowSize = markerSize * 2.0f;
                    sf::CircleShape glowRing(glowSize);
                    glowRing.setOrigin(glowSize, glowSize);
                    glowRing.setPosition(nodePos);
                    sf::Color glowColor = isDestination ? 
                        sf::Color(255, 215, 0, static_cast<sf::Uint8>(60 * fadeAlpha * nodePulse * nodeIntensity)) :
                        sf::Color(0, 200, 255, static_cast<sf::Uint8>(50 * fadeAlpha * nodePulse * nodeIntensity));
                    glowRing.setFillColor(glowColor);
                    window->draw(glowRing, neonStates);
                }
                
                if (segmentLengths[i] > 0) {
                    nodeAccumulatedLength += segmentLengths[i];
                }
            }
        }
        
        delete[] segmentLengths;
        delete[] segmentStarts;
        delete[] segmentEnds;
    }
    
    // Draw emergency route with bold line and animations
    void drawEmergencyRoute() {
        if (!emergencyRoute.active || emergencyRoute.pathVerticesCount < 2 || !nodeCoords) return;
        
        // Calculate pulsing glow effect (oscillates between 0.7 and 1.0)
        float pulsePhase = std::sin(emergencyRoute.pulseTime * 3.0f) * 0.15f + 0.85f;
        emergencyRoute.glowIntensity = pulsePhase;
        
        // Draw each segment with bold line and glow effect
        for (int i = 0; i < emergencyRoute.pathVerticesCount - 1; i++) {
            int from = emergencyRoute.pathVertices[i];
            int to = emergencyRoute.pathVertices[i + 1];
            
            if (from < 0 || from >= nodeCoordCount || to < 0 || to >= nodeCoordCount ||
                !nodeCoords[from].hasCoord || !nodeCoords[to].hasCoord) continue;
            
            sf::Vector2f a(nodeCoords[from].x, nodeCoords[from].y);
            sf::Vector2f b(nodeCoords[to].x, nodeCoords[to].y);
            sf::Vector2f diff = b - a;
            float length = std::sqrt(diff.x * diff.x + diff.y * diff.y);
            if (length <= 1.0f) continue;
            
            float angleDeg = std::atan2(diff.y, diff.x) * 180.f / 3.14159265f;
            
            // Draw glow effect (outer layer, larger and more transparent)
            sf::RectangleShape glow(sf::Vector2f(length, 20.f));
            glow.setOrigin(0.f, 10.f);
            glow.setPosition(a);
            glow.setRotation(angleDeg);
            sf::Uint8 glowAlpha = static_cast<sf::Uint8>(100 * emergencyRoute.glowIntensity);
            glow.setFillColor(sf::Color(0, 150, 255, glowAlpha));
            window->draw(glow);
            
            // Draw main bold line (thicker - 12px instead of 6px)
            sf::RectangleShape line(sf::Vector2f(length, 12.f));
            line.setOrigin(0.f, 6.f);
            line.setPosition(a);
            line.setRotation(angleDeg);
            sf::Uint8 lineAlpha = static_cast<sf::Uint8>(255 * emergencyRoute.glowIntensity);
            line.setFillColor(sf::Color(0, 150, 255, lineAlpha));
            line.setOutlineColor(sf::Color(100, 200, 255, lineAlpha));
            line.setOutlineThickness(2.f);
            window->draw(line);
            
            // Draw animated pulse effect (moving highlight along the line)
            float pulsePos = std::fmod(emergencyRoute.pulseTime * 0.5f, 1.0f);
            float pulseLength = length * 0.3f;
            float pulseStart = length * pulsePos;
            
            if (pulseStart + pulseLength <= length) {
                sf::RectangleShape pulse(sf::Vector2f(pulseLength, 14.f));
                pulse.setOrigin(0.f, 7.f);
                sf::Vector2f pulsePosWorld = a + (b - a) * (pulseStart / length);
                pulse.setPosition(pulsePosWorld);
                pulse.setRotation(angleDeg);
                pulse.setFillColor(sf::Color(255, 255, 255, 180));
                window->draw(pulse);
            }
        }
    }
    
    // Get the appropriate bus sprite texture based on bus number
    sf::Texture* getBusSpriteTexture(const std::string& busNo) {
        std::string busNoUpper = Utils::toUpper(Utils::trim(busNo));
        
        // Map bus numbers to specific sprites
        // B101 -> B101.png, B102 -> B102.png, etc.
        if (busNoUpper.find("B101") != string::npos && spriteBusB101Loaded) {
            return &spriteBusB101;
        } else if (busNoUpper.find("B102") != string::npos && spriteBusB102Loaded) {
            return &spriteBusB102;
        } else if (busNoUpper.find("B201") != string::npos && spriteBusB201Loaded) {
            return &spriteBusB201;
        } else if (busNoUpper.find("B305") != string::npos && spriteBusB305Loaded) {
            return &spriteBusB305;
        } else if (busNoUpper.find("B402") != string::npos && spriteBusB402Loaded) {
            return &spriteBusB402;
        }
        
        // Default fallback: try to match any available bus sprite
        if (spriteBusB101Loaded) return &spriteBusB101;
        if (spriteBusB102Loaded) return &spriteBusB102;
        if (spriteBusB201Loaded) return &spriteBusB201;
        if (spriteBusB305Loaded) return &spriteBusB305;
        if (spriteBusB402Loaded) return &spriteBusB402;
        
        return nullptr;
    }
    
    // Draw a single bus sprite
    void drawSingleBusSprite(BusVisual& busVisual) {
        if (busVisual.routeVerticesCount == 0 || !nodeCoords || !busVisual.bus) return;

        int fromIndex = busVisual.routeVertices[busVisual.currentSegment];
        int toIndex = busVisual.routeVertices[busVisual.currentSegment + 1];
        if (fromIndex < 0 || fromIndex >= nodeCoordCount ||
            toIndex < 0 || toIndex >= nodeCoordCount ||
            !nodeCoords[fromIndex].hasCoord || !nodeCoords[toIndex].hasCoord) {
            return;
        }

        sf::Vector2f a(nodeCoords[fromIndex].x, nodeCoords[fromIndex].y);
        sf::Vector2f b(nodeCoords[toIndex].x, nodeCoords[toIndex].y);
        sf::Vector2f diff = b - a;
        
        // Ensure orthogonal movement only (horizontal or vertical)
        // If movement is diagonal, constrain to horizontal or vertical based on larger component
        float absDx = std::abs(diff.x);
        float absDy = std::abs(diff.y);
        
        if (absDx > 0.1f && absDy > 0.1f) {
            // Diagonal movement detected - constrain to orthogonal
            if (absDx > absDy) {
                // Move horizontally only
                diff.y = 0.f;
                b.y = a.y;
            } else {
                // Move vertically only
                diff.x = 0.f;
                b.x = a.x;
            }
        }
        
        sf::Vector2f pos = a + (b - a) * busVisual.t;
        
        // Ensure position is on a road tile (snap to nearest road if needed)
        int tileX = worldToTileX(pos.x);
        int tileY = worldToTileY(pos.y);
        if (!isTileOnRoad(tileX, tileY)) {
            // Try to snap to nearest road tile (orthogonal neighbors only)
            bool found = false;
            for (int offset = 1; offset <= 2 && !found; offset++) {
                // Check orthogonal neighbors only (no diagonals)
                if (isTileOnRoad(tileX + offset, tileY)) {
                    pos.x = tileToWorldX(tileX + offset);
                    found = true;
                } else if (isTileOnRoad(tileX - offset, tileY)) {
                    pos.x = tileToWorldX(tileX - offset);
                    found = true;
                } else if (isTileOnRoad(tileX, tileY + offset)) {
                    pos.y = tileToWorldY(tileY + offset);
                    found = true;
                } else if (isTileOnRoad(tileX, tileY - offset)) {
                    pos.y = tileToWorldY(tileY - offset);
                    found = true;
                }
            }
        }

        float angleDeg = busVisual.currentAngle;

        // Get the appropriate bus sprite based on bus number
        sf::Texture* busTex = getBusSpriteTexture(busVisual.bus->busNo);
        if (busTex) {
            sf::Sprite busSprite(*busTex);
            sf::FloatRect bounds = busSprite.getLocalBounds();
            busSprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
            busSprite.setPosition(pos);
            busSprite.setRotation(angleDeg);
            window->draw(busSprite);
        } else {
            // Fallback: use colored rectangle if no sprite available
            sf::RectangleShape busRect(sf::Vector2f(40.f, 24.f));
            busRect.setOrigin(20.f, 12.f);
            busRect.setPosition(pos);
            busRect.setRotation(angleDeg);
            busRect.setFillColor(sf::Color(255, 200, 0));
            busRect.setOutlineColor(sf::Color::Black);
            busRect.setOutlineThickness(2.f);
            window->draw(busRect);
        }
    }

    // Draw all tracked bus sprites
    void drawBusSprite() {
        if (trackedBusesCount == 0) return;
        
        for (int i = 0; i < trackedBusesCount; i++) {
            drawSingleBusSprite(trackedBuses[i]);
        }
    }
    
    // Draw ambulance sprite
    void drawAmbulanceSprite() {
        if (!emergencyRoute.active || emergencyRoute.pathVerticesCount < 2 || !nodeCoords) return;
        
        int fromIndex = emergencyRoute.pathVertices[emergencyRoute.currentSegment];
        int toIndex = emergencyRoute.pathVertices[emergencyRoute.currentSegment + 1];
        if (fromIndex < 0 || fromIndex >= nodeCoordCount ||
            toIndex < 0 || toIndex >= nodeCoordCount ||
            !nodeCoords[fromIndex].hasCoord || !nodeCoords[toIndex].hasCoord) {
            return;
        }
        
        sf::Vector2f a(nodeCoords[fromIndex].x, nodeCoords[fromIndex].y);
        sf::Vector2f b(nodeCoords[toIndex].x, nodeCoords[toIndex].y);
        sf::Vector2f pos = a + (b - a) * emergencyRoute.t;
        
        float angleDeg = emergencyRoute.currentAngle;
        
    }
    
    // Draw pulsing marker
    void drawPulsingMarker() {
        if (!pulsingMarker.active || pulsingMarker.vertexIndex < 0 || 
            pulsingMarker.vertexIndex >= nodeCoordCount || 
            !nodeCoords[pulsingMarker.vertexIndex].hasCoord) {
            return;
        }
        
        float x = nodeCoords[pulsingMarker.vertexIndex].x;
        float y = nodeCoords[pulsingMarker.vertexIndex].y;
        
        float pulsePhase = std::sin(pulsingMarker.pulseTime * 3.f) * 0.5f + 0.5f;
        float baseRadius = 30.f;
        float pulseRadius = baseRadius + 10.f * pulsePhase;
        sf::Uint8 pulseAlpha = static_cast<sf::Uint8>(150 + 105 * pulsePhase);
        
        sf::CircleShape marker(pulseRadius);
        marker.setOrigin(pulseRadius, pulseRadius);
        marker.setPosition(x, y);
        marker.setFillColor(sf::Color(0, 255, 255, pulseAlpha));
        marker.setOutlineColor(sf::Color(0, 200, 200, 255));
        marker.setOutlineThickness(2.f);
        window->draw(marker);
        
        float innerRadius = baseRadius * 0.6f;
        sf::CircleShape inner(innerRadius);
        inner.setOrigin(innerRadius, innerRadius);
        inner.setPosition(x, y);
        inner.setFillColor(sf::Color(0, 255, 255, 200));
        window->draw(inner);
    }
    
    // ---------------------------------------------------------------------
    // Overlay drawing (lists, search results, errors)
    // ---------------------------------------------------------------------
    // Helper function to wrap text to fit within a maximum width
    void wrapTextLine(const string& line, float maxWidth, int charSize, string*& wrappedLines, int& wrappedCount, int& wrappedCapacity) {
        if (!fontLoaded || maxWidth <= 0) {
            // If font not loaded or invalid width, just add the line as-is
            if (wrappedCount >= wrappedCapacity || wrappedLines == nullptr) {
                int newCapacity = (wrappedCapacity == 0) ? 10 : wrappedCapacity * 2;
                string* newLines = new string[newCapacity];
                if (wrappedLines && wrappedCount > 0) {
                    for (int i = 0; i < wrappedCount; i++) {
                        newLines[i] = wrappedLines[i];
                    }
                    delete[] wrappedLines;
                }
                wrappedLines = newLines;
                wrappedCapacity = newCapacity;
            }
            wrappedLines[wrappedCount++] = line;
            return;
        }
        
        sf::Text measureText;
        measureText.setFont(uiFont);
        measureText.setCharacterSize(charSize);
        
        // Check if line fits
        measureText.setString(line);
        sf::FloatRect bounds = measureText.getLocalBounds();
        
        if (bounds.width <= maxWidth) {
            // Line fits, add it as-is
            if (wrappedCount >= wrappedCapacity || wrappedLines == nullptr) {
                int newCapacity = (wrappedCapacity == 0) ? 10 : wrappedCapacity * 2;
                string* newLines = new string[newCapacity];
                if (wrappedLines && wrappedCount > 0) {
                    for (int i = 0; i < wrappedCount; i++) {
                        newLines[i] = wrappedLines[i];
                    }
                    delete[] wrappedLines;
                }
                wrappedLines = newLines;
                wrappedCapacity = newCapacity;
            }
            wrappedLines[wrappedCount++] = line;
            return;
        }
        
        // Line is too long, need to wrap it
        // Try to break at word boundaries first
        size_t startPos = 0;
        while (startPos < line.length()) {
            // Find the longest substring that fits
            size_t endPos = startPos;
            size_t lastSpace = startPos;
            
            while (endPos < line.length()) {
                string currentSubstr = line.substr(startPos, endPos - startPos + 1);
                measureText.setString(currentSubstr);
                bounds = measureText.getLocalBounds();
                
                if (bounds.width > maxWidth) {
                    // This substring is too long
                    break;
                }
                
                if (line[endPos] == ' ') {
                    lastSpace = endPos;
                }
                endPos++;
            }
            
            // If we found a space, break there; otherwise break at current position
            if (lastSpace > startPos && endPos < line.length()) {
                endPos = lastSpace + 1;
            } else if (endPos == startPos) {
                // Even a single character is too wide, force it anyway
                endPos = startPos + 1;
            }
            
            // Extract the substring
            string wrappedLine = line.substr(startPos, endPos - startPos);
            // Trim leading/trailing spaces
            while (wrappedLine.length() > 0 && wrappedLine[0] == ' ') {
                wrappedLine = wrappedLine.substr(1);
                if (endPos < line.length()) endPos++;
            }
            while (wrappedLine.length() > 0 && wrappedLine[wrappedLine.length() - 1] == ' ') {
                wrappedLine = wrappedLine.substr(0, wrappedLine.length() - 1);
            }
            
            if (wrappedLine.length() > 0) {
                if (wrappedCount >= wrappedCapacity || wrappedLines == nullptr) {
                    int newCapacity = (wrappedCapacity == 0) ? 10 : wrappedCapacity * 2;
                    string* newLines = new string[newCapacity];
                    if (wrappedLines && wrappedCount > 0) {
                        // Copy all existing elements (wrappedCount is at most wrappedCapacity, newCapacity is larger)
                        for (int i = 0; i < wrappedCount && i < wrappedCapacity; i++) {
                            newLines[i] = wrappedLines[i];
                        }
                        delete[] wrappedLines;
                    }
                    wrappedLines = newLines;
                    wrappedCapacity = newCapacity;
                }
                // After potential reallocation, wrappedCount is guaranteed to be < wrappedCapacity
                if (wrappedCount < wrappedCapacity) {
                    wrappedLines[wrappedCount++] = wrappedLine;
                }
            }
            
            startPos = endPos;
            // Skip leading spaces on next line
            while (startPos < line.length() && line[startPos] == ' ') {
                startPos++;
            }
        }
    }
    
    void setOverlay(const std::string& title,
                    string* lines,
                    int linesCount,
                    int s,
                    int displayType = 0,
                    string* imagePaths = nullptr,
                    int imageCount = 0) {
        overlayState = s;
        overlayContent.title = title;
        overlayContent.displayType = displayType;
        clearOverlayLines();
        
        // Start animation when overlay appears
        if (s != OVERLAY_NONE) {
            overlayAlpha = 0.0f;
            overlayScale = 0.0f;
            overlayAnimationTime = 0.0f;
            overlayAnimating = true;
        } else {
            overlayAnimating = false;
        }
        if (linesCount > 0 && lines) {
            // Calculate available width for text wrapping (only if window is available)
            float maxTextWidth = 0.f;
            if (window) {
                sf::Vector2u winSize = window->getSize();
                float panelWidth = winSize.x * 0.6f;
                maxTextWidth = panelWidth - 64.f; // Account for padding (32px on each side)
            } else {
                // Fallback: use a reasonable default width if window not available
                maxTextWidth = 600.f;
            }
            
            // Wrap all lines
            string* wrappedLines = nullptr;
            int wrappedCount = 0;
            int wrappedCapacity = 0;
            
            for (int i = 0; i < linesCount; i++) {
                wrapTextLine(lines[i], maxTextWidth, 28, wrappedLines, wrappedCount, wrappedCapacity);
            }
            
            // Store wrapped lines
            if (wrappedCount > 0 && wrappedLines) {
                overlayContent.lines = new string[wrappedCount];
                if (overlayContent.lines) {
                    overlayContent.linesCount = wrappedCount;
                    overlayContent.linesCapacity = wrappedCount;
                    for (int i = 0; i < wrappedCount; i++) {
                        overlayContent.lines[i] = wrappedLines[i];
                    }
                }
                delete[] wrappedLines;
            } else {
                // Fallback: store lines as-is if wrapping failed
                overlayContent.lines = new string[linesCount];
                if (overlayContent.lines) {
                    overlayContent.linesCount = linesCount;
                    overlayContent.linesCapacity = linesCount;
                    for (int i = 0; i < linesCount; i++) {
                        overlayContent.lines[i] = lines[i];
                    }
                }
            }
        }
        
        // Store image paths if provided
        if (imageCount > 0 && imagePaths) {
            overlayContent.imagePaths = new string[imageCount];
            overlayContent.imageCount = imageCount;
            overlayContent.imageCapacity = imageCount;
            for (int i = 0; i < imageCount; i++) {
                overlayContent.imagePaths[i] = imagePaths[i];
            }
        }
        
        overlayState = s;
        overlayScrollOffset = 0.f;
        overlayMaxScroll = 0.f;
        
        // Start animation when overlay appears
        if (s != OVERLAY_NONE) {
            overlayAlpha = 0.0f;
            overlayScale = 0.0f;
            overlayAnimationTime = 0.0f;
            overlayAnimating = true;
        } else {
            overlayAnimating = false;
        }
    }
    
    // Draw vignette effect (darken corners to focus attention)
    void drawVignetteEffect() {
        sf::Vector2f viewSize = mapView.getSize();
        sf::Vector2f viewCenter = mapView.getCenter();
        
        // Calculate view bounds
        float startX = viewCenter.x - viewSize.x / 2.f;
        float startY = viewCenter.y - viewSize.y / 2.f;
        float endX = viewCenter.x + viewSize.x / 2.f;
        float endY = viewCenter.y + viewSize.y / 2.f;
        
        // Draw vignette using gradient-like circles at corners
        float vignetteRadius = std::max(viewSize.x, viewSize.y) * 0.7f;
        float vignetteAlpha = 100.f;
        
        // Top-left corner vignette
        sf::CircleShape corner1(vignetteRadius);
        corner1.setPosition(startX - vignetteRadius * 0.3f, startY - vignetteRadius * 0.3f);
        corner1.setFillColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(vignetteAlpha)));
        corner1.setOrigin(vignetteRadius, vignetteRadius);
        window->draw(corner1);
        
        // Top-right corner vignette
        sf::CircleShape corner2(vignetteRadius);
        corner2.setPosition(endX + vignetteRadius * 0.3f, startY - vignetteRadius * 0.3f);
        corner2.setFillColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(vignetteAlpha)));
        corner2.setOrigin(vignetteRadius, vignetteRadius);
        window->draw(corner2);
        
        // Bottom-left corner vignette
        sf::CircleShape corner3(vignetteRadius);
        corner3.setPosition(startX - vignetteRadius * 0.3f, endY + vignetteRadius * 0.3f);
        corner3.setFillColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(vignetteAlpha)));
        corner3.setOrigin(vignetteRadius, vignetteRadius);
        window->draw(corner3);
        
        // Bottom-right corner vignette
        sf::CircleShape corner4(vignetteRadius);
        corner4.setPosition(endX + vignetteRadius * 0.3f, endY + vignetteRadius * 0.3f);
        corner4.setFillColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(vignetteAlpha)));
        corner4.setOrigin(vignetteRadius, vignetteRadius);
        window->draw(corner4);
    }
    
    // Draw building connections (only between buildings, not all nodes)
    void drawBuildingConnections() {
        if (!transportGraph || !nodeCoords) return;
        
        int n = transportGraph->getNumVertices();
        for (int i = 0; i < n; i++) {
            string nameI = Utils::toUpper(transportGraph->getVertexName(i));
            
            // Check if node i is a building
            bool isBuildingI = (nameI.find("SCHOOL") != string::npos ||
                               nameI.find("COLLEGE") != string::npos ||
                               nameI.find("UNIVERSITY") != string::npos ||
                               nameI.find("HOSPITAL") != string::npos ||
                               nameI.find("CLINIC") != string::npos ||
                               nameI.find("PIMS") != string::npos ||
                               nameI.find("SHIFA") != string::npos ||
                               nameI.find("MALL") != string::npos ||
                               nameI.find("MARKET") != string::npos ||
                               nameI.find("CENTURUS") != string::npos ||
                               nameI.find("CENTaurus") != string::npos ||
                               nameI.find("GIGA") != string::npos);
            
            if (!isBuildingI) continue;
            
            GraphNode* adj = transportGraph->adjList[i];
            sf::Vector2f start(nodeCoords[i].x, nodeCoords[i].y);
            
            while (adj) {
                int j = adj->vertex;
                if (i < j && j >= 0 && j < nodeCoordCount) {
                    string nameJ = Utils::toUpper(transportGraph->getVertexName(j));
                    
                    // Check if node j is also a building
                    bool isBuildingJ = (nameJ.find("SCHOOL") != string::npos ||
                                       nameJ.find("COLLEGE") != string::npos ||
                                       nameJ.find("UNIVERSITY") != string::npos ||
                                       nameJ.find("HOSPITAL") != string::npos ||
                                       nameJ.find("CLINIC") != string::npos ||
                                       nameJ.find("PIMS") != string::npos ||
                                       nameJ.find("SHIFA") != string::npos ||
                                       nameJ.find("MALL") != string::npos ||
                                       nameJ.find("MARKET") != string::npos ||
                                       nameJ.find("CENTURUS") != string::npos ||
                                       nameJ.find("CENTaurus") != string::npos ||
                                       nameJ.find("GIGA") != string::npos);
                    
                    // Only draw connection if both are buildings
                    if (isBuildingJ) {
                        sf::Vector2f end(nodeCoords[j].x, nodeCoords[j].y);
                        drawBuildingConnection(start, end, isEdgeInActivePath(i, j));
                    }
                }
                adj = adj->next;
            }
        }
    }
    
    // Draw a connection line between two buildings (purple with glow effect)
    void drawBuildingConnection(const sf::Vector2f& a, const sf::Vector2f& b, bool highlight) {
            sf::Vector2f diff = b - a;
            float length = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        if (length <= 1.0f) return;
        
        float angleDeg = std::atan2(diff.y, diff.x) * 180.f / 3.14159265f;
        
        // Draw glow effect (outer, semi-transparent purple)
        sf::RectangleShape glow(sf::Vector2f(length, 8.f));
        glow.setOrigin(0.f, 4.f);
        glow.setPosition(a);
        glow.setRotation(angleDeg);
        glow.setFillColor(sf::Color(150, 50, 200, 80)); // Purple glow
        window->draw(glow);
        
        // Draw main purple path (thick, vibrant purple)
        sf::RectangleShape connection(sf::Vector2f(length, 6.f));
        connection.setOrigin(0.f, 3.f);
        connection.setPosition(a);
        connection.setRotation(angleDeg);
            
            if (highlight) {
            connection.setFillColor(sf::Color(255, 100, 255, 220)); // Bright magenta for highlighted path
            } else {
            connection.setFillColor(sf::Color(180, 80, 220, 200)); // Vibrant purple for normal connections
            }
            
        window->draw(connection);
    }

    bool isEdgeInActivePath(int from, int to) const {
        for (int i = 0; i < activePathEdgesCount; i++) {
            if ((activePathEdges[i].from == from && activePathEdges[i].to == to) ||
                (activePathEdges[i].from == to && activePathEdges[i].to == from)) {
                return true;
            }
        }
        return false;
    }

    // Draw building shadows layer (before buildings for proper depth)
    void drawBuildingShadowsLayer() {
        if (!transportGraph || !nodeCoords) return;

        int n = transportGraph->getNumVertices();
        for (int i = 0; i < n; i++) {
            float x = nodeCoords[i].x;
            float y = nodeCoords[i].y;
            string name = Utils::toUpper(transportGraph->getVertexName(i));
            
            // Check if this is a building
            bool isBuilding = (name.find("SCHOOL") != string::npos ||
                             name.find("COLLEGE") != string::npos ||
                             name.find("UNIVERSITY") != string::npos ||
                             name.find("HOSPITAL") != string::npos ||
                             name.find("CLINIC") != string::npos ||
                             name.find("PIMS") != string::npos ||
                             name.find("SHIFA") != string::npos ||
                             name.find("MALL") != string::npos ||
                             name.find("MARKET") != string::npos ||
                             name.find("CENTURUS") != string::npos ||
                             name.find("CENTaurus") != string::npos ||
                             name.find("GIGA") != string::npos);
            
            if (isBuilding) {
                // Draw flattened black ellipse shadow
                float shadowRadius = 25.f * 1.8f; // Match building scale
                sf::CircleShape shadow(shadowRadius);
                shadow.setOrigin(shadowRadius, shadowRadius * 0.5f);
                shadow.setPosition(x, y - 5.f); // At building feet
                shadow.setScale(1.0f, 0.5f); // Flattened ellipse
                shadow.setFillColor(sf::Color(0, 0, 0, 100)); // Alpha=100
                shadow.setOutlineThickness(0);
                window->draw(shadow);
            }
        }
    }
    
    // Draw pulsing selection highlights for buildings in active path
    void drawBuildingSelectionHighlights() {
        if (state != SHOWING_PATH || activePathEdgesCount == 0) return;
        if (!transportGraph || !nodeCoords) return;
        
        // Collect unique vertices in the path
        bool* pathVertices = new bool[nodeCoordCount];
        for (int i = 0; i < nodeCoordCount; i++) {
            pathVertices[i] = false;
        }
        
        for (int i = 0; i < activePathEdgesCount; i++) {
            pathVertices[activePathEdges[i].from] = true;
            pathVertices[activePathEdges[i].to] = true;
        }
        
        // Pulse animation
        float t = pathPulseClock.getElapsedTime().asSeconds();
        float pulsePhase = std::sin(t * 5.f) * 0.5f + 0.5f; // 0 to 1
        sf::Uint8 ringAlpha = static_cast<sf::Uint8>(100 + 100 * pulsePhase);
        
        int n = transportGraph->getNumVertices();
        for (int i = 0; i < n && i < nodeCoordCount; i++) {
            if (!pathVertices[i]) continue;
            
            float x = nodeCoords[i].x;
            float y = nodeCoords[i].y;
            
            // Draw pulsing ring (Yellow/Cyan alternating)
            float ringRadius = 40.f + 10.f * pulsePhase; // Pulsing size
            sf::CircleShape ring(ringRadius);
            ring.setOrigin(ringRadius, ringRadius);
            ring.setPosition(x, y - 20.f);
            ring.setFillColor(sf::Color(0, 0, 0, 0)); // Transparent fill
            ring.setOutlineColor(sf::Color(255, 255, 0, ringAlpha)); // Yellow
            ring.setOutlineThickness(3.f);
            window->draw(ring);
            
            // Draw inner cyan ring
            float innerRadius = ringRadius - 5.f;
            sf::CircleShape innerRing(innerRadius);
            innerRing.setOrigin(innerRadius, innerRadius);
            innerRing.setPosition(x, y - 20.f);
            innerRing.setFillColor(sf::Color(0, 0, 0, 0));
            innerRing.setOutlineColor(sf::Color(0, 255, 255, ringAlpha)); // Cyan
            innerRing.setOutlineThickness(2.f);
            window->draw(innerRing);
        }
        
        delete[] pathVertices;
    }

    void drawNodesAndBuildings() {
        if (!transportGraph || !nodeCoords) return;

        int n = transportGraph->getNumVertices();
        for (int i = 0; i < n; i++) {
            float x = nodeCoords[i].x;
            float y = nodeCoords[i].y;
            string name = Utils::toUpper(transportGraph->getVertexName(i));
            
            bool hasBuilding = false;
            
            // This function is kept for structure but no longer draws buildings from assets/buildings/

            // For stops without buildings, draw a bus stop icon
            if (!hasBuilding) {
                drawBusStopIcon(x, y);
            }
        }
    }

    // Draw shadow/highlight under buildings (enhanced for 3D effect)
    void drawBuildingShadow(float x, float y) {
        // Scale shadow to match larger buildings (1.8x scale factor)
        float shadowScale = 1.8f;
        float shadowRadius = 20.f * shadowScale;
        
        // Draw a flattened black ellipse as shadow (grounded look)
        sf::CircleShape shadow(shadowRadius);
        shadow.setOrigin(shadowRadius, shadowRadius * 0.5f);
        shadow.setPosition(x, y + 15.f * shadowScale);
        shadow.setScale(1.0f, 0.4f); // Flattened ellipse for grounded appearance
        shadow.setFillColor(sf::Color(0, 0, 0, 100)); // Alpha 100 as specified
        shadow.setOutlineThickness(0);
        window->draw(shadow);
    }
    
    // Draw ground patch (concrete/pavement) under specific facilities
    void drawGroundPatch(float x, float y, const string& buildingType) {
        // Draw concrete/pavement patch for hospitals and major facilities
        bool needsGroundPatch = (buildingType.find("HOSPITAL") != string::npos ||
                                buildingType.find("CLINIC") != string::npos ||
                                buildingType.find("PIMS") != string::npos ||
                                buildingType.find("SHIFA") != string::npos ||
                                buildingType.find("MALL") != string::npos ||
                                buildingType.find("MARKET") != string::npos);
        
        if (needsGroundPatch) {
            float patchSize = 80.f * 1.8f; // Match building scale
            sf::RectangleShape patch(sf::Vector2f(patchSize, patchSize));
            patch.setOrigin(patchSize / 2.f, patchSize / 2.f);
            patch.setPosition(x, y + 10.f); // Slightly below building base
            patch.setFillColor(sf::Color(120, 120, 120, 200)); // Concrete grey
            patch.setOutlineColor(sf::Color(100, 100, 100, 255));
            patch.setOutlineThickness(1.f);
            window->draw(patch);
        }
    }

    // Draw bus stop icon for empty stops
    void drawBusStopIcon(float x, float y) {
        // Draw a small blue pole/circle to represent a bus stop
        sf::CircleShape stopIcon(8.f);
        stopIcon.setOrigin(8.f, 8.f);
        stopIcon.setPosition(x, y);
        stopIcon.setFillColor(sf::Color(60, 120, 200, 240));
        stopIcon.setOutlineColor(sf::Color(100, 160, 255, 255));
        stopIcon.setOutlineThickness(2.f);
        window->draw(stopIcon);
        
        // Draw a small pole line
        sf::RectangleShape pole(sf::Vector2f(2.f, 12.f));
        pole.setOrigin(1.f, 0.f);
        pole.setPosition(x, y + 8.f);
        pole.setFillColor(sf::Color(100, 160, 255, 255));
        window->draw(pole);
    }

    // Gradient heatmap overlay with heat blobs (opaque center, transparent edges)
    void drawHeatmapOverlay() {
        // Comprehensive safety checks - fail fast if anything looks wrong
        if (!window) {
            heatmapEnabled = false; // Disable if window is invalid
            return;
        }
        if (!window->isOpen()) {
            heatmapEnabled = false;
            return;
        }
        if (!sectorPopulations) {
            heatmapEnabled = false; // Disable if data is missing
            return;
        }
        if (sectorPopulationsCount <= 0) {
            heatmapEnabled = false;
            return;
        }
        if (sectorPopulationsCount > sectorPopulationsCapacity) {
            heatmapEnabled = false; // Data corruption detected
            return;
        }
        if (sectorPopulationsCapacity <= 0) {
            heatmapEnabled = false;
            return;
        }
        if (sectorPopulationsCapacity > 10000) {
            heatmapEnabled = false; // Unreasonable capacity - likely corruption
            return;
        }
        
        // Make a local copy of the data we need to avoid issues if array is modified during drawing
        // This prevents crashes if the array is reallocated or deleted while we're drawing
        struct LocalSectorData {
            float x;
            float y;
            int population;
        };
        
        int safeCount = (sectorPopulationsCount < sectorPopulationsCapacity) ? 
                        sectorPopulationsCount : sectorPopulationsCapacity;
        if (safeCount <= 0 || safeCount > 1000) return; // Sanity check
        
        LocalSectorData* localData = new (std::nothrow) LocalSectorData[safeCount];
        if (!localData) return; // Memory allocation failed
        
        // Copy data - use simple direct access but validate immediately
        // If this crashes, the array memory is invalid and we can't safely proceed
        int validCount = 0;
        
        for (int i = 0; i < safeCount && i < sectorPopulationsCapacity; i++) {
            // Direct access - if this crashes, the memory is invalid and we can't proceed safely
            // We'll let the try-catch in the render function handle it
            float x = sectorPopulations[i].centerX;
            float y = sectorPopulations[i].centerY;
            int population = sectorPopulations[i].population;
            
            // Validate immediately - if values are invalid, skip this entry
            if (x == x && y == y && // Not NaN
                x >= -100000.f && x <= 100000.f &&
                y >= -100000.f && y <= 100000.f &&
                population >= 0 && population < 10000000) { // Reasonable population limit
                localData[validCount].x = x;
                localData[validCount].y = y;
                localData[validCount].population = population;
                validCount++;
            }
        }
        
        if (validCount == 0) {
            delete[] localData;
            return;
        }
        
        // Find maximum population for scaling
        int maxPopulation = 0;
        for (int i = 0; i < validCount; i++) {
            if (localData[i].population > maxPopulation) {
                maxPopulation = localData[i].population;
            }
        }
        
        if (maxPopulation == 0) {
            delete[] localData;
            return; // No population data
        }
        
        sf::RenderStates states;
        states.blendMode = sf::BlendAlpha;
        
        // Draw heatmap blobs using local copy
        for (int i = 0; i < validCount; i++) {
            if (!window || !window->isOpen()) break; // Window closed during drawing
            
            // Use local copy - no array access needed
            float x = localData[i].x;
            float y = localData[i].y;
            int population = localData[i].population;
            
            // Validate coordinates (check for NaN, infinity, or invalid values)
            // Check for reasonable coordinate ranges and invalid float values
            if (x != x || y != y || // NaN check (NaN != NaN)
                x < -10000.f || x > 10000.f || 
                y < -10000.f || y > 10000.f) {
                continue; // Skip invalid coordinates
            }
            
            // Validate population
            if (population < 0) continue;
            
            // Calculate alpha based on population (normalized to 0-1, then scaled)
            float normalizedPop = static_cast<float>(population) / static_cast<float>(maxPopulation);
            // Clamp normalizedPop to valid range [0, 1]
            if (normalizedPop < 0.f) normalizedPop = 0.f;
            if (normalizedPop > 1.f) normalizedPop = 1.f;
            
                float baseAlpha = (80.f + normalizedPop * 120.f) * heatmapAlpha; // Range: 80-200 with fade
            float blobRadius = 80.f + normalizedPop * 120.f; // Range: 80-200 pixels
            // Add pulse effect
            float pulse = 0.98f + 0.02f * std::sin(visualizationPulseTime);
            blobRadius *= pulse;
            
            // Validate calculated values
            if (baseAlpha < 0.f || baseAlpha > 255.f) continue;
            if (blobRadius <= 0.f || blobRadius > 1000.f) continue;
            
            // Create gradient heat blob using multiple overlapping circles
            // Draw multiple layers for smooth gradient effect
            for (int layer = 0; layer < 6; layer++) {
                if (!window || !window->isOpen()) break; // Window closed during drawing
                
                float layerRadius = blobRadius * (1.f - layer * 0.15f);
                float layerAlpha = baseAlpha * (1.f - layer * 0.2f);
                
                // Validate layerRadius (must be positive and reasonable)
                if (layerRadius <= 0.f || layerRadius > 1000.f) continue;
                
                // Clamp layerAlpha to valid range [0, 255]
                if (layerAlpha < 0.f) layerAlpha = 0.f;
                if (layerAlpha > 255.f) layerAlpha = 255.f;
                
                // Color gradient: Red (high) -> Orange -> Yellow (low)
                sf::Uint8 red, green, blue;
                if (normalizedPop > 0.66f) {
                    // High population: Red
                    red = 255;
                    float greenCalc = 50.f * (1.f - normalizedPop);
                    if (greenCalc < 0.f) greenCalc = 0.f;
                    if (greenCalc > 255.f) greenCalc = 255.f;
                    green = static_cast<sf::Uint8>(greenCalc);
                    blue = 0;
                } else if (normalizedPop > 0.33f) {
                    // Medium population: Orange
                    red = 255;
                    float greenCalc = 100.f + 100.f * normalizedPop;
                    if (greenCalc < 0.f) greenCalc = 0.f;
                    if (greenCalc > 255.f) greenCalc = 255.f;
                    green = static_cast<sf::Uint8>(greenCalc);
                    blue = 0;
                } else {
                    // Low population: Yellow
                    float redCalc = 200.f + 55.f * normalizedPop;
                    float greenCalc = 200.f + 55.f * normalizedPop;
                    if (redCalc < 0.f) redCalc = 0.f;
                    if (redCalc > 255.f) redCalc = 255.f;
                    if (greenCalc < 0.f) greenCalc = 0.f;
                    if (greenCalc > 255.f) greenCalc = 255.f;
                    red = static_cast<sf::Uint8>(redCalc);
                    green = static_cast<sf::Uint8>(greenCalc);
                    blue = 0;
                }
                
                // Final validation of color values
                if (red > 255) red = 255;
                if (green > 255) green = 255;
                if (blue > 255) blue = 255;
                
                try {
                    // Create circle shape with validated radius
                    if (layerRadius <= 0.f || layerRadius > 1000.f) continue;
                    if (layerAlpha < 0.f || layerAlpha > 255.f) continue;
                    
                    // Ensure radius is reasonable for SFML (minimum 1.0, maximum 1000.0)
                    float safeRadius = layerRadius;
                    if (safeRadius < 1.0f) safeRadius = 1.0f;
                    if (safeRadius > 1000.0f) safeRadius = 1000.0f;
                    
                    // Create circle with safe radius
                    sf::CircleShape heat(safeRadius);
                    heat.setOrigin(safeRadius, safeRadius);
                    heat.setPosition(x, y);
                    
                    // Ensure alpha is in valid range
                    sf::Uint8 safeAlpha = static_cast<sf::Uint8>(layerAlpha);
                    if (safeAlpha > 255) safeAlpha = 255;
                    
                    heat.setFillColor(sf::Color(red, green, blue, safeAlpha));
                    
                    // Final check before drawing
                    if (window && window->isOpen()) {
                        window->draw(heat, states);
                    }
                } catch (const std::exception&) {
                    // Skip this circle if there's any error creating/drawing it
                    continue;
                } catch (...) {
                    // Catch any other exceptions
                    continue;
                }
            }
        }
        
        // Clean up local copy
        delete[] localData;
    }
    
    // Safer heatmap drawing that rebuilds data from tree instead of using array
    void drawHeatmapOverlaySafe() {
        if (!window || !window->isOpen()) {
            heatmapEnabled = false;
            return;
        }
        if (!popModule || !transportGraph || !nodeCoords) {
            heatmapEnabled = false;
            return;
        }
        
        NaryTree* populationTree = popModule->getTree();
        if (!populationTree) {
            heatmapEnabled = false;
            return;
        }
        
        TreeNode* root = populationTree->getRoot();
        if (!root) {
            heatmapEnabled = false;
            return;
        }
        
        // Collect sector data directly from tree (avoid using problematic array)
        SectorData sectors[50];
        int sectorCount = 0;
        int maxPopulation = 0;
        
        // Traverse tree to collect sectors and their populations
        collectSectorDataForHeatmap(root, sectors, sectorCount, 50, maxPopulation);
        
        if (sectorCount == 0 || maxPopulation == 0) {
            return; // No data to display
        }
        
        sf::RenderStates states;
        states.blendMode = sf::BlendAlpha;
        
        // Draw heatmap using collected data
        for (int i = 0; i < sectorCount; i++) {
            if (!window || !window->isOpen()) break;
            
            float x = sectors[i].x;
            float y = sectors[i].y;
            int population = sectors[i].population;
            
            // Validate coordinates
            if (x != x || y != y || x < -10000.f || x > 10000.f || y < -10000.f || y > 10000.f) {
                continue;
            }
            
            if (population <= 0) continue;
            
            float normalizedPop = static_cast<float>(population) / static_cast<float>(maxPopulation);
            if (normalizedPop < 0.f) normalizedPop = 0.f;
            if (normalizedPop > 1.f) normalizedPop = 1.f;
            
            float blobRadius = 80.f + normalizedPop * 120.f;
            float baseAlpha = 80.f + normalizedPop * 120.f;
            
            if (blobRadius <= 0.f || blobRadius > 1000.f) continue;
            if (baseAlpha < 0.f || baseAlpha > 255.f) continue;
            
            // Draw simple heat blob (single circle instead of multiple layers for safety)
            float safeRadius = blobRadius;
            if (safeRadius < 1.0f) safeRadius = 1.0f;
            if (safeRadius > 1000.0f) safeRadius = 1000.0f;
            
            sf::Uint8 red, green, blue;
            if (normalizedPop > 0.66f) {
                red = 255;
                green = static_cast<sf::Uint8>(50 * (1.f - normalizedPop));
                blue = 0;
            } else if (normalizedPop > 0.33f) {
                red = 255;
                green = static_cast<sf::Uint8>(100 + 100 * normalizedPop);
                blue = 0;
            } else {
                red = static_cast<sf::Uint8>(200 + 55 * normalizedPop);
                green = static_cast<sf::Uint8>(200 + 55 * normalizedPop);
                blue = 0;
            }
            
            sf::Uint8 alpha = static_cast<sf::Uint8>(baseAlpha);
            if (alpha > 255) alpha = 255;
            
            try {
                sf::CircleShape heat(safeRadius);
                heat.setOrigin(safeRadius, safeRadius);
                heat.setPosition(x, y);
                heat.setFillColor(sf::Color(red, green, blue, alpha));
                
                if (window && window->isOpen()) {
                    window->draw(heat, states);
                }
            } catch (...) {
                continue;
            }
        }
        
        // Draw color scale box/legend
        if (window && window->isOpen() && fontLoaded) {
            sf::Vector2u winSize = window->getSize();
            float scaleBoxWidth = 200.f;
            float scaleBoxHeight = 180.f;
            float scaleBoxX = 20.f;
            float scaleBoxY = 20.f;
            
            // Draw background box with border
            sf::RectangleShape scaleBox(sf::Vector2f(scaleBoxWidth, scaleBoxHeight));
            scaleBox.setPosition(scaleBoxX, scaleBoxY);
            scaleBox.setFillColor(sf::Color(255, 255, 255, 230)); // White with transparency
            scaleBox.setOutlineColor(sf::Color(0, 0, 0, 255)); // Black border
            scaleBox.setOutlineThickness(2.f);
            window->draw(scaleBox);
            
            // Draw title
            sf::Text titleText;
            titleText.setFont(uiFont);
            titleText.setCharacterSize(30); // Increased font size
            titleText.setFillColor(sf::Color(0, 0, 0, 255)); // Black text
            titleText.setString("Population Density");
            titleText.setPosition(scaleBoxX + 10.f, scaleBoxY + 10.f);
            window->draw(titleText);
            
            // Draw color gradient bar
            float barWidth = 160.f;
            float barHeight = 20.f;
            float barX = scaleBoxX + 20.f;
            float barY = scaleBoxY + 50.f;
            
            // Draw gradient rectangles
            int gradientSteps = 20;
            float stepWidth = barWidth / static_cast<float>(gradientSteps);
            for (int i = 0; i < gradientSteps; i++) {
                float normalizedPop = static_cast<float>(i) / static_cast<float>(gradientSteps - 1);
                if (normalizedPop < 0.f) normalizedPop = 0.f;
                if (normalizedPop > 1.f) normalizedPop = 1.f;
                
                sf::Uint8 red, green, blue;
                if (normalizedPop > 0.66f) {
                    red = 255;
                    green = static_cast<sf::Uint8>(50 * (1.f - normalizedPop));
                    blue = 0;
                } else if (normalizedPop > 0.33f) {
                    red = 255;
                    green = static_cast<sf::Uint8>(100 + 100 * normalizedPop);
                    blue = 0;
                } else {
                    red = static_cast<sf::Uint8>(200 + 55 * normalizedPop);
                    green = static_cast<sf::Uint8>(200 + 55 * normalizedPop);
                    blue = 0;
                }
                
                sf::RectangleShape gradientRect(sf::Vector2f(stepWidth, barHeight));
                gradientRect.setPosition(barX + i * stepWidth, barY);
                gradientRect.setFillColor(sf::Color(red, green, blue, 255));
                window->draw(gradientRect);
            }
            
            // Draw border around gradient bar
            sf::RectangleShape barBorder(sf::Vector2f(barWidth, barHeight));
            barBorder.setPosition(barX, barY);
            barBorder.setFillColor(sf::Color::Transparent);
            barBorder.setOutlineColor(sf::Color(0, 0, 0, 255));
            barBorder.setOutlineThickness(1.f);
            window->draw(barBorder);
            
            // Draw labels
            float labelY = barY + barHeight + 15.f;
            float labelX = barX;
            
            // Low label
            sf::Text lowLabel;
            lowLabel.setFont(uiFont);
            lowLabel.setCharacterSize(28); // Increased font size
            lowLabel.setFillColor(sf::Color(0, 0, 0, 255));
            lowLabel.setString("Low");
            lowLabel.setPosition(labelX, labelY);
            window->draw(lowLabel);
            
            // High label (right-aligned)
            sf::Text highLabel;
            highLabel.setFont(uiFont);
            highLabel.setCharacterSize(28); // Increased font size
            highLabel.setFillColor(sf::Color(0, 0, 0, 255));
            highLabel.setString("High");
            sf::FloatRect highBounds = highLabel.getLocalBounds();
            highLabel.setPosition(barX + barWidth - highBounds.width, labelY);
            window->draw(highLabel);
            
            // Draw population range
            float rangeY = labelY + 25.f;
            sf::Text rangeText;
            rangeText.setFont(uiFont);
            rangeText.setCharacterSize(28); // Increased font size
            rangeText.setFillColor(sf::Color(0, 0, 0, 255));
            std::ostringstream rangeOss;
            rangeOss << "Max: " << maxPopulation;
            rangeText.setString(rangeOss.str());
            rangeText.setPosition(labelX, rangeY);
            window->draw(rangeText);
        }
    }
    
    // Helper to collect sector data directly from tree
    void collectSectorDataForHeatmap(TreeNode* node, SectorData* sectors, int& sectorCount, int maxSectors, int& maxPopulation) {
        if (!node || sectorCount >= maxSectors) return;
        
        if (node->type == "Sector") {
            int residentCount = countResidentsInSubtreeForHeatmap(node);
            if (residentCount > 0) {
                // Find location for this sector
                float centerX = 1000.f;
                float centerY = 1000.f;
                
                string sectorName = Utils::toUpper(node->data);
                int n = transportGraph->getNumVertices();
                for (int j = 0; j < n && j < nodeCoordCount; j++) {
                    string stopName = Utils::toUpper(transportGraph->getVertexName(j));
                    if (stopName.find(sectorName) != string::npos || sectorName.find(stopName) != string::npos) {
                        if (nodeCoords[j].hasCoord) {
                            centerX = nodeCoords[j].x;
                            centerY = nodeCoords[j].y;
                            break;
                        }
                    }
                }
                
                // If not found, use default distribution
                if (centerX == 1000.f && centerY == 1000.f) {
                    centerX = 500.f + (sectorCount % 10) * 200.f;
                    centerY = 500.f + (sectorCount / 10) * 200.f;
                }
                
                sectors[sectorCount].x = centerX;
                sectors[sectorCount].y = centerY;
                sectors[sectorCount].population = residentCount;
                
                if (residentCount > maxPopulation) {
                    maxPopulation = residentCount;
                }
                
                sectorCount++;
            }
        }
        
        // Recursively traverse children and siblings
        if (node->firstChild) {
            collectSectorDataForHeatmap(node->firstChild, sectors, sectorCount, maxSectors, maxPopulation);
        }
        if (node->nextSibling) {
            collectSectorDataForHeatmap(node->nextSibling, sectors, sectorCount, maxSectors, maxPopulation);
        }
    }
    
    // Helper to count residents in subtree
    int countResidentsInSubtreeForHeatmap(TreeNode* node) {
        if (!node) return 0;
        int count = 0;
        if (node->type == "Resident") count = 1;
        if (node->firstChild) count += countResidentsInSubtreeForHeatmap(node->firstChild);
        if (node->nextSibling) count += countResidentsInSubtreeForHeatmap(node->nextSibling);
        return count;
    }

    void drawBuildingSprite(sf::Sprite& sprite,
                            sf::RectangleShape& fallback,
                            bool loaded,
                            float x,
                            float y) {
        // Scale factor for 3D-like larger appearance (1.8x for noticeable size increase)
        float scaleFactor = 1.8f;
        
        if (loaded) {
            // Get texture size for proper origin calculation
            sf::FloatRect bounds = sprite.getLocalBounds();
            
            // Set origin to center-bottom for proper positioning (3D sprites typically pivot from bottom)
            sprite.setOrigin(bounds.width / 2.f, bounds.height);
            
            // Apply larger scale for 3D appearance
            sprite.setScale(scaleFactor, scaleFactor);
            
            // Position the sprite (y adjusted upward since origin is at bottom)
            sprite.setPosition(x, y);
            
            window->draw(sprite);
        } else {
            // Scale up fallback shape as well
            sf::FloatRect bounds = fallback.getLocalBounds();
            fallback.setOrigin(bounds.width / 2.f, bounds.height);
            fallback.setScale(scaleFactor, scaleFactor);
            fallback.setPosition(x, y);
            window->draw(fallback);
        }
    }


    // ---------------------------------------------------------------------
    // Overlay drawing (lists, search results, errors)
    // ---------------------------------------------------------------------
    void buildErrorOverlay(const std::string& message) {
        string* lines = new string[1];
        lines[0] = message;
        setOverlay("Error", lines, 1, OVERLAY_ERROR);
        delete[] lines;
    }

    void buildInfoOverlay(const std::string& title,
                          const std::string& message) {
        string* lines = new string[1];
        lines[0] = message;
        setOverlay(title, lines, 1, OVERLAY_ERROR);
        delete[] lines;
    }
    
    // Helper: Get school logo path from school name
    std::string getSchoolLogoPath(const std::string& schoolName) {
        std::string nameUpper = Utils::toUpper(Utils::trim(schoolName));
        
        // Match Beaconhouse (case-insensitive)
        if (nameUpper.find("BEACONHOUSE") != std::string::npos) {
            return "assets/sprites/Beaconhouse.png";
        }
        // Match City School (check for "CITY" - "SCHOOL" is optional)
        else if (nameUpper.find("CITY") != std::string::npos) {
            return "assets/sprites/City.png";
        }
        // Match Roots (case-insensitive) - handles "Roots Millennium", "Roots", etc.
        else if (nameUpper.find("ROOTS") != std::string::npos) {
            return "assets/sprites/Roots.png";
        }
        // Default school logo
        return "assets/buildings/school.png";
    }
    
    // Helper: Get medicine image path from medicine name
    std::string getMedicineImagePath(const std::string& medicineName) {
        std::string nameUpper = Utils::toUpper(medicineName);
        if (nameUpper.find("PANADOL") != std::string::npos) {
            return "assets/sprites/panadol.png";
        } else if (nameUpper.find("BRUFEN") != std::string::npos) {
            return "assets/sprites/brufen.png";
        } else if (nameUpper.find("DISPRIN") != std::string::npos) {
            return "assets/sprites/disprin.png";
        } else if (nameUpper.find("AUGMENTIN") != std::string::npos) {
            return "assets/sprites/augmentin.png";
        } else if (nameUpper.find("ZYRTEC") != std::string::npos) {
            return "assets/sprites/Zyrtec.png";
        }
        // Default medicine image (use a generic one if available)
        return "assets/sprites/panadol.png";
    }

    // Build "Top Schools" overlay matching EducationModule::topSchools() output exactly
    void buildTopSchoolsOverlay() {
        if (!eduModule) {
            buildErrorOverlay("Error: Education module not available!");
            return;
        }
        
        // Use EducationModule's allSchools array (same data source as text-based system)
        // We need to access the internal school data - for now, read from CSV to match
        // In a full integration, we'd expose a getter for allSchools
        std::ifstream file("SmartCity_dataset/schools.csv");
        if (!file.is_open()) {
            buildErrorOverlay("Error: No schools data available!");
            return;
        }

        std::string line;
        if (!std::getline(file, line)) {
            buildErrorOverlay("Error: No schools data available!");
            file.close();
            return;
        }

        struct SchoolRow {
            std::string name;
            std::string sector;
            double rating = 0.0;
            std::string subjects;
        };
        SchoolRow* schools = new SchoolRow[100];
        int schoolCount = 0;
        int schoolCapacity = 100;

        while (std::getline(file, line)) {
            if (line.length() == 0) continue;
            if (schoolCount >= schoolCapacity) break;
            string fields[5];
            int parsed = Utils::parseCSVLine(line, fields, 5);
            if (parsed < 5) continue;
            if (!Utils::isValidDouble(fields[3])) continue;
            double rating = Utils::stringToDouble(fields[3]);
            if (rating < 0.0 || rating > 5.0) continue; // Validate rating range
            SchoolRow r;
            r.name = fields[1];
            r.sector = fields[2];
            r.rating = rating;
            r.subjects = fields[4];
            schools[schoolCount] = r;
            schoolCount++;
        }
        file.close();

        if (schoolCount == 0) {
            delete[] schools;
            buildErrorOverlay("No schools available to display.");
            return;
        }

        // Simple bubble sort by rating descending (matching text-based system)
        for (int i = 0; i < schoolCount - 1; i++) {
            for (int j = 0; j < schoolCount - i - 1; j++) {
                if (schools[j].rating < schools[j + 1].rating) {
                    SchoolRow temp = schools[j];
                    schools[j] = schools[j + 1];
                    schools[j + 1] = temp;
                }
            }
        }

        // Display top 3 (matching text-based system)
        int displayCount = (schoolCount < 3) ? schoolCount : 3;
        int maxLines = displayCount * 4 + 1; // Header + 4 lines per school
        string* lines = new string[maxLines];
        string* imagePaths = new string[displayCount];
        int linesCount = 0;
        
        lines[linesCount++] = "=== Top 3 Schools (by Rating) ===";
        
        for (int i = 0; i < displayCount; i++) {
            std::ostringstream oss1;
            oss1 << (i + 1) << ". " << schools[i].name;
            lines[linesCount++] = oss1.str();
            
            lines[linesCount++] = "   Sector: " + schools[i].sector;
            
            std::ostringstream oss2;
            oss2 << "   Rating: " << schools[i].rating;
            lines[linesCount++] = oss2.str();
            
            lines[linesCount++] = "   Subjects: " + schools[i].subjects;
            
            // Get school logo path
            imagePaths[i] = getSchoolLogoPath(schools[i].name);
        }

        setOverlay("Top Schools", lines, linesCount, OVERLAY_TOP_SCHOOLS, 2, imagePaths, displayCount);
        delete[] schools;
        delete[] lines;
        delete[] imagePaths;
    }

    // Build facilities overlay from CSV (or show message if missing)
    void buildFacilitiesOverlay() {
        std::ifstream file("SmartCity_dataset/facilities.csv");
        if (!file.is_open()) {
            buildErrorOverlay("Could not open facilities.csv.\nUsing mock data in backend only.");
            return;
        }

        std::string line;
        if (!std::getline(file, line)) {
            buildErrorOverlay("facilities.csv is empty.");
            file.close();
            return;
        }

        string* lines = new string[100];
        int linesCount = 0;
        int linesCapacity = 100;
        while (std::getline(file, line)) {
            if (line.length() == 0) continue;
            if (linesCount >= linesCapacity) break;
            string fields[5];
            int parsed = Utils::parseCSVLine(line, fields, 5);
            if (parsed < 4) continue;
            string id = fields[0];
            string name = fields[1];
            string type = fields[2];
            string location = fields[3];
            string sector = (parsed >= 5 ? fields[4] : "");

            std::string row = type + " - " + name + "  [" + location;
            if (sector.length() > 0) {
                row += " (" + sector + ")]";
            } else {
                row += "]";
            }
            lines[linesCount++] = row;
        }
        file.close();

        if (linesCount == 0) {
            delete[] lines;
            buildErrorOverlay("No facilities found in CSV.");
            return;
        }

        setOverlay("Public Facilities", lines, linesCount, OVERLAY_FACILITIES);
        delete[] lines;
    }

    // Build school hierarchy tree viewer matching EducationModule::displaySchoolHierarchy() output
    void buildSchoolHierarchyOverlay() {
        if (!eduModule) {
            buildErrorOverlay("Error: Education module not available!");
            return;
        }
        SchoolTree* tree = eduModule->getTree();
        if (!tree) {
            buildErrorOverlay("Error: School tree not initialized!");
            return;
        }
        
        // Match exact output format: "=== School Organizational Hierarchy ==="
        std::stringstream ss;
        ss << "=== School Organizational Hierarchy ===" << "\n";
        traverseSchoolTreeToString(tree->getRoot(), ss, 0);
        string content = ss.str();
        
        // Split into lines for display
        string* lines = new string[1000];
        int linesCount = 0;
        int linesCapacity = 1000;
        std::istringstream iss(content);
        string line;
        while (std::getline(iss, line) && linesCount < linesCapacity - 1) {
            lines[linesCount++] = line;
        }
        
        setOverlay("School Hierarchy", lines, linesCount, OVERLAY_TREE_VIEWER);
        delete[] lines;
    }
    
    // Helper: Traverse school tree to string with indentation
    void traverseSchoolTreeToString(SchoolTreeNode* node, std::stringstream& ss, int level) {
        if (!node) return;
        
        // Add indentation (tabs)
        for (int i = 0; i < level; i++) {
            ss << "\t";
        }
        ss << node->data << "\n";
        
        // Traverse children first, then siblings
        traverseSchoolTreeToString(node->firstChild, ss, level + 1);
        traverseSchoolTreeToString(node->nextSibling, ss, level);
    }
    
    // Build professional heatmap table overlay with color coding
    void buildHeatmapTableOverlay() {
        if (!sectorPopulations || sectorPopulationsCount == 0 || sectorPopulationsCount > sectorPopulationsCapacity) {
            string* lines = new string[2];
            lines[0] = "=== Population Heatmap ===";
            lines[1] = "No population data available.";
            setOverlay("Population Heatmap", lines, 2, OVERLAY_TREE_VIEWER);
            delete[] lines;
            return;
        }
        
        // Find maximum population for scaling
        int maxPopulation = 0;
        for (int i = 0; i < sectorPopulationsCount && i < sectorPopulationsCapacity; i++) {
            if (sectorPopulations[i].population > maxPopulation) {
                maxPopulation = sectorPopulations[i].population;
            }
        }
        
        if (maxPopulation == 0) {
            string* lines = new string[2];
            lines[0] = "=== Population Heatmap ===";
            lines[1] = "No population data available.";
            setOverlay("Population Heatmap", lines, 2, OVERLAY_TREE_VIEWER);
            delete[] lines;
            return;
        }
        
        // Sort sectors by population (descending)
        int safeCount = (sectorPopulationsCount < sectorPopulationsCapacity) ? sectorPopulationsCount : sectorPopulationsCapacity;
        SectorPopulation* sorted = new SectorPopulation[safeCount];
        for (int i = 0; i < safeCount; i++) {
            sorted[i] = sectorPopulations[i];
        }
        
        // Simple bubble sort by population
        for (int i = 0; i < safeCount - 1; i++) {
            for (int j = 0; j < safeCount - 1 - i; j++) {
                if (sorted[j].population < sorted[j + 1].population) {
                    SectorPopulation temp = sorted[j];
                    sorted[j] = sorted[j + 1];
                    sorted[j + 1] = temp;
                }
            }
        }
        
        // Build table lines with color indicators
        int maxLines = safeCount + 10;
        string* lines = new string[maxLines];
        int linesCount = 0;
        
        lines[linesCount++] = "==========================================";
        lines[linesCount++] = "    POPULATION HEATMAP TABLE";
        lines[linesCount++] = "==========================================";
        lines[linesCount++] = "";
        lines[linesCount++] = "Sector          | Population | Density";
        lines[linesCount++] = "------------------------------------------";
        
        for (int i = 0; i < safeCount && linesCount < maxLines - 1; i++) {
            float normalizedPop = static_cast<float>(sorted[i].population) / static_cast<float>(maxPopulation);
            double percentage = (sorted[i].population * 100.0) / maxPopulation;
            
            // Determine density level and color indicator
            string densityLevel;
            string colorIndicator;
            if (normalizedPop > 0.75f) {
                densityLevel = "Very High";
                colorIndicator = "[RED]";
            } else if (normalizedPop > 0.50f) {
                densityLevel = "High";
                colorIndicator = "[ORANGE]";
            } else if (normalizedPop > 0.25f) {
                densityLevel = "Medium";
                colorIndicator = "[YELLOW]";
            } else {
                densityLevel = "Low";
                colorIndicator = "[GREEN]";
            }
            
            // Format sector name (pad to 15 chars)
            string sectorName = sorted[i].sectorName;
            if (sectorName.length() > 15) {
                sectorName = sectorName.substr(0, 12) + "...";
            }
            while (sectorName.length() < 15) {
                sectorName += " ";
            }
            
            // Format population (pad to 11 chars)
            string popStr = std::to_string(sorted[i].population);
            while (popStr.length() < 11) {
                popStr = " " + popStr;
            }
            
            // Build line
            std::ostringstream oss;
            oss << sectorName << " | " << popStr << " | " << densityLevel << " " << colorIndicator 
                << " (" << std::fixed << std::setprecision(1) << percentage << "%)";
            lines[linesCount++] = oss.str();
        }
        
        // Add legend lines with bounds checking
        if (linesCount < maxLines) lines[linesCount++] = "";
        if (linesCount < maxLines) lines[linesCount++] = "Legend:";
        if (linesCount < maxLines) lines[linesCount++] = "[RED]    = Very High Density (>75%)";
        if (linesCount < maxLines) lines[linesCount++] = "[ORANGE] = High Density (50-75%)";
        if (linesCount < maxLines) lines[linesCount++] = "[YELLOW] = Medium Density (25-50%)";
        if (linesCount < maxLines) lines[linesCount++] = "[GREEN]  = Low Density (<25%)";
        
        setOverlay("Population Heatmap", lines, linesCount, OVERLAY_TREE_VIEWER);
        delete[] sorted;
        delete[] lines;
    }
    
    // Build census report overlay matching PopulationModule::censusReport() output exactly
    void buildCensusReportOverlay() {
        if (!popModule) {
            buildErrorOverlay("Error: Population module not properly initialized!");
            return;
        }
        
        HashTable* citizenTable = popModule->getCitizenTable();
        NaryTree* tree = popModule->getTree();
        
        if (!citizenTable || !tree) {
            buildErrorOverlay("Error: Population module not properly initialized!");
            return;
        }
        
        int totalCitizens = citizenTable->getSize();
        if (totalCitizens == 0) {
            string* lines = new string[2];
            lines[0] = "=== Census Report ===";
            lines[1] = "No citizens loaded in the system.";
            setOverlay("Census Report", lines, 2, OVERLAY_TREE_VIEWER);
            delete[] lines;
            return;
        }
        
        // Get all citizens from hash table (same as text-based system)
        void** allValues = new void*[totalCitizens];
        int count = 0;
        citizenTable->getAllValues(allValues, count);
        
        // Ensure count doesn't exceed allocated size
        if (count > totalCitizens) count = totalCitizens;
        
        // Initialize statistics (matching text-based system)
        struct OccupationPair {
            string key;
            int value;
            OccupationPair* next;
            OccupationPair() : value(0), next(nullptr) {}
        };
        OccupationPair* occupationHead = nullptr;
        
        int ageGroupCount[5] = {0, 0, 0, 0, 0};
        string ageGroupNames[5] = {"0-18", "19-35", "36-50", "51-65", "65+"};
        int maleCount = 0;
        int femaleCount = 0;
        
        // Process each citizen (same logic as text-based system)
        for (int i = 0; i < count; i++) {
            Citizen* citizen = (Citizen*)allValues[i];
            if (!citizen) continue;
            
            // Count occupation
            OccupationPair* current = occupationHead;
            bool found = false;
            while (current) {
                if (current->key == citizen->occupation) {
                    current->value++;
                    found = true;
                    break;
                }
                current = current->next;
            }
            if (!found) {
                OccupationPair* newPair = new OccupationPair();
                newPair->key = citizen->occupation;
                newPair->value = 1;
                newPair->next = occupationHead;
                occupationHead = newPair;
            }
            
            // Count age groups
            if (citizen->age <= 18) ageGroupCount[0]++;
            else if (citizen->age <= 35) ageGroupCount[1]++;
            else if (citizen->age <= 50) ageGroupCount[2]++;
            else if (citizen->age <= 65) ageGroupCount[3]++;
            else ageGroupCount[4]++;
            
            // Determine gender from CNIC (same logic as text-based system)
            string cnic = citizen->cnic;
            if (cnic.length() >= 2) {
                size_t lastDashPosSize = cnic.find_last_of('-');
                int lastDashPos = (lastDashPosSize != string::npos) ? static_cast<int>(lastDashPosSize) : -1;
                if (lastDashPos != -1 && lastDashPos > 0) {
                    char genderDigit = cnic[lastDashPos - 1];
                    if (genderDigit >= '0' && genderDigit <= '9') {
                        int digit = genderDigit - '0';
                        if (digit % 2 == 0) femaleCount++;
                        else maleCount++;
                    } else if (lastDashPos >= 2) {
                        genderDigit = cnic[lastDashPos - 2];
                        if (genderDigit >= '0' && genderDigit <= '9') {
                            int digit = genderDigit - '0';
                            if (digit % 2 == 0) femaleCount++;
                            else maleCount++;
                        }
                    }
                } else {
                    char lastDigit = cnic[static_cast<int>(cnic.length() - 1)];
                    if (lastDigit >= '0' && lastDigit <= '9') {
                        int digit = lastDigit - '0';
                        if (digit % 2 == 0) femaleCount++;
                        else maleCount++;
                    }
                }
            }
        }
        
        // Build output matching text-based system format exactly
        int maxLines = 20 + count; // Estimate
        string* lines = new string[maxLines];
        int linesCount = 0;
        
        lines[linesCount++] = "==========================================";
        lines[linesCount++] = "         CENSUS REPORT";
        lines[linesCount++] = "==========================================";
        {
            std::ostringstream oss;
            oss << "Total Population: " << totalCitizens;
            lines[linesCount++] = oss.str();
        }
        lines[linesCount++] = "";
        lines[linesCount++] = "--- Age Distribution ---";
        for (int i = 0; i < 5; i++) {
            double percentage = (totalCitizens > 0) ? (ageGroupCount[i] * 100.0 / totalCitizens) : 0.0;
            std::ostringstream oss;
            oss << ageGroupNames[i] << " years: " << ageGroupCount[i] << " (" 
                << std::fixed << std::setprecision(2) << percentage << "%)";
            lines[linesCount++] = oss.str();
        }
        lines[linesCount++] = "";
        lines[linesCount++] = "--- Occupation Summary ---";
        OccupationPair* occ = occupationHead;
        while (occ) {
            double percentage = (totalCitizens > 0) ? (occ->value * 100.0 / totalCitizens) : 0.0;
            std::ostringstream oss;
            oss << occ->key << ": " << occ->value << " (" 
                << std::fixed << std::setprecision(2) << percentage << "%)";
            lines[linesCount++] = oss.str();
            occ = occ->next;
        }
        lines[linesCount++] = "";
        lines[linesCount++] = "--- Gender Ratio ---";
        {
            double malePercentage = (totalCitizens > 0) ? (maleCount * 100.0 / totalCitizens) : 0.0;
            std::ostringstream oss;
            oss << "Male: " << maleCount << " (" << std::fixed << std::setprecision(2) << malePercentage << "%)";
            lines[linesCount++] = oss.str();
        }
        {
            double femalePercentage = (totalCitizens > 0) ? (femaleCount * 100.0 / totalCitizens) : 0.0;
            std::ostringstream oss;
            oss << "Female: " << femaleCount << " (" << std::fixed << std::setprecision(2) << femalePercentage << "%)";
            lines[linesCount++] = oss.str();
        }
        if (maleCount > 0 && femaleCount > 0) {
            double ratio = (double)maleCount / femaleCount;
            std::ostringstream oss;
            oss << "Gender Ratio (M:F): " << std::fixed << std::setprecision(2) << ratio << ":1";
            lines[linesCount++] = oss.str();
        }
        lines[linesCount++] = "==========================================";
        
        // Clean up occupation list
        while (occupationHead) {
            OccupationPair* temp = occupationHead;
            occupationHead = occupationHead->next;
            delete temp;
        }
        delete[] allValues;
        
        setOverlay("Census Report", lines, linesCount, OVERLAY_TREE_VIEWER);
        delete[] lines;
    }
    
    // Helper: Traverse census tree to string
    void traverseCensusTreeToString(TreeNode* node, std::stringstream& ss, int level) {
        if (!node) return;
        
        for (int i = 0; i < level; i++) {
            ss << "\t";
        }
        ss << node->data << "\n";
        
        TreeNode* child = node->firstChild;
        while (child) {
            traverseCensusTreeToString(child, ss, level + 1);
            child = child->nextSibling;
        }
    }
    
    // Build sector population data for heatmap
    void buildSectorPopulationData() {
        if (!popModule || !transportGraph || !nodeCoords) return;
        
        NaryTree* populationTree = popModule->getTree();
        if (!populationTree) return;
        
        TreeNode* root = populationTree->getRoot();
        if (!root) return;
        
        // Collect sector populations from tree (matching BonusModule logic)
        int maxSectors = 50;
        string* sectors = new string[maxSectors];
        int* populations = new int[maxSectors];
        int sectorCount = 0;
        
        // Initialize arrays
        for (int i = 0; i < maxSectors; i++) {
            sectors[i] = "";
            populations[i] = 0;
        }
        
        // Traverse tree to collect sector data
        collectSectorDataFromTree(root, sectors, populations, sectorCount, maxSectors);
        
        // Expand sectorPopulations array if needed
        if (sectorPopulationsCapacity < sectorCount) {
            int newCapacity = sectorCount * 2;
            if (newCapacity < 50) newCapacity = 50;
            SectorPopulation* newArray = new SectorPopulation[newCapacity];
            if (sectorPopulations) {
                for (int i = 0; i < sectorPopulationsCount; i++) {
                    newArray[i] = sectorPopulations[i];
                }
                delete[] sectorPopulations;
            }
            sectorPopulations = newArray;
            sectorPopulationsCapacity = newCapacity;
        }
        
        // Map sectors to map coordinates and store population data
        sectorPopulationsCount = 0;
        for (int i = 0; i < sectorCount; i++) {
            if (sectors[i].length() == 0) continue;
            
            // Find sector location in graph (search for sector name in stop names)
            float centerX = 1000.f; // Default center
            float centerY = 1000.f;
            bool foundLocation = false;
            
            int n = transportGraph->getNumVertices();
            for (int j = 0; j < n && j < nodeCoordCount; j++) {
                string stopName = Utils::toUpper(transportGraph->getVertexName(j));
                string sectorUpper = Utils::toUpper(sectors[i]);
                
                // Check if sector name appears in stop name (e.g., "F-8" in "F-8 Markaz")
                if (stopName.find(sectorUpper) != string::npos || 
                    sectorUpper.find(stopName) != string::npos) {
                    if (nodeCoords[j].hasCoord) {
                        centerX = nodeCoords[j].x;
                        centerY = nodeCoords[j].y;
                        foundLocation = true;
                        break;
                    }
                }
            }
            
            // If not found, try to find by sector pattern (F-8, G-10, etc.)
            if (!foundLocation) {
                // Try to extract sector from citizen data or use default distribution
                // For now, distribute sectors across the map
                float sectorX = 500.f + (i % 10) * 200.f;
                float sectorY = 500.f + (i / 10) * 200.f;
                centerX = sectorX;
                centerY = sectorY;
            }
            
            if (sectorPopulationsCount < sectorPopulationsCapacity) {
                sectorPopulations[sectorPopulationsCount].sectorName = sectors[i];
                sectorPopulations[sectorPopulationsCount].population = populations[i];
                sectorPopulations[sectorPopulationsCount].centerX = centerX;
                sectorPopulations[sectorPopulationsCount].centerY = centerY;
                sectorPopulationsCount++;
            }
        }
        
        delete[] sectors;
        delete[] populations;
    }
    
    // Helper function to collect sector data from tree (matching BonusModule logic)
    void collectSectorDataFromTree(TreeNode* node, string* sectors, int* populations, int& sectorCount, int maxSectors) {
        if (!node) return;
        
        // If this is a Sector node, count residents in it
        if (node->type == "Sector") {
            int residentCount = countResidentsInSubtree(node);
            
            // Check if sector already exists
            bool found = false;
            for (int i = 0; i < sectorCount; i++) {
                if (sectors[i] == node->data) {
                    populations[i] += residentCount;
                    found = true;
                    break;
                }
            }
            
            // Add new sector if not found
            if (!found && sectorCount < maxSectors) {
                sectors[sectorCount] = node->data;
                populations[sectorCount] = residentCount;
                sectorCount++;
            }
        }
        
        // Recursively traverse children and siblings
        collectSectorDataFromTree(node->firstChild, sectors, populations, sectorCount, maxSectors);
        collectSectorDataFromTree(node->nextSibling, sectors, populations, sectorCount, maxSectors);
    }
    
    // Count residents in a subtree (matching BonusModule logic)
    int countResidentsInSubtree(TreeNode* node) {
        if (!node) return 0;
        int count = 0;
        if (node->type == "Resident") count = 1;
        count += countResidentsInSubtree(node->firstChild);
        count += countResidentsInSubtree(node->nextSibling);
        return count;
    }
    
    // Activate find nearest mall with camera panning and pulsing marker
    void activateFindNearestMall(const std::string& userLocation) {
        if (!commModule || !transportGraph || !nodeCoords) {
            buildErrorOverlay("Required modules not available.");
            return;
        }
        
        std::string locNorm = Utils::toUpper(userLocation);
        int userVertex = transportGraph->findVertex(locNorm);
        if (userVertex == -1) {
            buildErrorOverlay("Location '" + userLocation + "' not found.");
            return;
        }
        
        // Use CommercialModule's findNearestMall logic
        int n = transportGraph->getNumVertices();
        int* parent = new int[n];
        double* dist = new double[n];
        if (!parent || !dist) {
            if (parent) delete[] parent;
            if (dist) delete[] dist;
            return;
        }
        
        transportGraph->dijkstra(userVertex, 0, parent, dist);
        
        // Find nearest mall
        double minDistance = 999999.0;
        int nearestMallVertex = -1;
        std::string nearestMallName = "";
        const double INF = 999999.0;
        
        // Get malls from CommercialModule (we need access to mall array)
        // For now, search for vertices with "MALL" in name
        for (int i = 0; i < n; i++) {
            string name = Utils::toUpper(transportGraph->getVertexName(i));
            if ((name.find("MALL") != string::npos ||
                 name.find("CENTURUS") != string::npos ||
                 name.find("CENTaurus") != string::npos ||
                 name.find("GIGA") != string::npos) &&
                dist[i] < minDistance && dist[i] < INF && dist[i] > 0) {
                minDistance = dist[i];
                nearestMallVertex = i;
                nearestMallName = transportGraph->getVertexName(i);
            }
        }
        
        delete[] parent;
        delete[] dist;
        
        if (nearestMallVertex == -1) {
            buildErrorOverlay("No accessible mall found.");
            return;
        }
        
        // Set pulsing marker
        pulsingMarker.vertexIndex = nearestMallVertex;
        pulsingMarker.pulseTime = 0.f;
        pulsingMarker.active = true;
        pulsingMarker.label = "Nearest Mall: " + nearestMallName;
        pulsingMarker.distance = minDistance;
        
        // Pan camera to nearest mall
        if (nearestMallVertex < nodeCoordCount && nodeCoords[nearestMallVertex].hasCoord) {
            mapView.setCenter(nodeCoords[nearestMallVertex].x, nodeCoords[nearestMallVertex].y);
        }
        
        // Show result overlay
        string* lines = new string[3];
        lines[0] = "Nearest Mall: " + nearestMallName;
        {
            std::ostringstream oss;
            oss << "Distance: " << std::fixed << std::setprecision(2) << minDistance << " km";
            lines[1] = oss.str();
        }
        lines[2] = "Location marked on map";
        setOverlay("Nearest Mall Found", lines, 3, OVERLAY_SEARCH_RESULT);
        delete[] lines;
    }
    
    // Build facility type selection overlay
    void buildFacilityTypeSelectionOverlay() {
        string* lines = new string[3];
        lines[0] = "Select Facility Type:";
        lines[1] = "1. Mosque";
        lines[2] = "2. Park";
        setOverlay("Select Facility Type", lines, 3, OVERLAY_SEARCH_RESULT);
        delete[] lines;
        // Note: For full implementation, add click handlers for type selection
        // For now, use a simplified approach: prompt user to type facility type
    }
    
    // Activate find nearest facility matching PublicFacilitiesModule::findNearestFacility() output
    void activateFindNearestFacility(const std::string& userLocation, const std::string& facilityType) {
        if (!pubModule || !transportGraph || !nodeCoords) {
            buildErrorOverlay("Error: Transport graph not available for distance calculation!");
            return;
        }
        
        if (userLocation.length() == 0) {
            buildErrorOverlay("Error: User location cannot be empty!");
            return;
        }
        
        // Use same logic as PublicFacilitiesModule::findNearestFacility()
        std::string locNorm = Utils::toUpper(userLocation);
        int userVertex = transportGraph->findVertex(locNorm);
        
        // Fuzzy matching (same as text-based system)
        if (userVertex == -1) {
            int graphSize = transportGraph->getNumVertices();
            string bestMatch = "";
            int bestMatchVertex = -1;
            
            for (int i = 0; i < graphSize; i++) {
                string stopName = transportGraph->getVertexName(i);
                string normalizedStop = Utils::toUpper(stopName);
                
                if (normalizedStop.find(locNorm) != string::npos || 
                    locNorm.find(normalizedStop) != string::npos) {
                    bestMatch = stopName;
                    bestMatchVertex = i;
                    break;
                }
            }
            
            if (bestMatchVertex != -1) {
                userVertex = bestMatchVertex;
            }
        }
        
        if (userVertex == -1) {
            buildErrorOverlay("Warning: Location '" + userLocation + "' not found in transport network.");
            return;
        }
        
        int n = transportGraph->getNumVertices();
        if (n <= 0) {
            buildErrorOverlay("Error: Graph is empty!");
            return;
        }
        
        int* parent = new int[n];
        double* dist = new double[n];
        if (!parent || !dist) {
            buildErrorOverlay("Error: Memory allocation failed!");
            if (parent) delete[] parent;
            if (dist) delete[] dist;
            return;
        }
        
        transportGraph->dijkstra(userVertex, 0, parent, dist);
        
        // Find nearest facility of specified type (matching text-based logic)
        double minDistance = 999999.0;
        int nearestFacilityVertex = -1;
        std::string nearestFacilityName = "";
        std::string nearestFacilitySector = "";
        Facility* facilityAtUserLocation = nullptr;
        const double INF = 999999.0;
        
        // Search for facilities matching the type (would use PublicFacilitiesModule's facility array)
        // For now, search graph vertices
        for (int i = 0; i < n; i++) {
            string name = Utils::toUpper(transportGraph->getVertexName(i));
            string typeUpper = Utils::toUpper(facilityType);
            bool matchesType = false;
            
            if (typeUpper == "MOSQUE" && name.find("MOSQUE") != string::npos) matchesType = true;
            else if (typeUpper == "PARK" && name.find("PARK") != string::npos) matchesType = true;
            else if (typeUpper == "LIBRARY" && name.find("LIBRARY") != string::npos) matchesType = true;
            
            if (matchesType) {
                if (i == userVertex) {
                    // Facility at user location
                    facilityAtUserLocation = nullptr; // Would set from module
                    continue;
                }
                
                if (dist[i] < minDistance && dist[i] < INF && dist[i] > 0) {
                    minDistance = dist[i];
                    nearestFacilityVertex = i;
                    nearestFacilityName = transportGraph->getVertexName(i);
                }
            }
        }
        
        delete[] parent;
        delete[] dist;
        
        // Match exact output format from text-based system
        if (facilityAtUserLocation) {
            string* lines = new string[3];
            lines[0] = "You are already at a " + facilityType + " facility!";
            lines[1] = "Location: " + nearestFacilityName; // Would use facility->location
            lines[2] = "";
            setOverlay("Nearest Facility", lines, 3, OVERLAY_SEARCH_RESULT);
            delete[] lines;
            return;
        }
        
        if (nearestFacilityVertex == -1) {
            buildErrorOverlay("No accessible " + facilityType + " facility found in the transport network.");
            return;
        }
        
        // Set pulsing marker
        pulsingMarker.vertexIndex = nearestFacilityVertex;
        pulsingMarker.pulseTime = 0.f;
        pulsingMarker.active = true;
        pulsingMarker.label = "Nearest " + facilityType + ": " + nearestFacilityName;
        pulsingMarker.distance = minDistance;
        
        // Pan camera to nearest facility
        if (nearestFacilityVertex < nodeCoordCount && nodeCoords[nearestFacilityVertex].hasCoord) {
            mapView.setCenter(nodeCoords[nearestFacilityVertex].x, nodeCoords[nearestFacilityVertex].y);
        }
        
        // Show result overlay matching text-based system format
        string* lines = new string[4];
        lines[0] = "=== Nearest " + facilityType + " Facility ===";
        lines[1] = "Facility: " + nearestFacilityName;
        lines[2] = "Location: " + nearestFacilityName; // Would include sector
        {
            std::ostringstream oss;
            oss << "Distance: " << minDistance << " km";
            lines[3] = oss.str();
        }
        setOverlay("Nearest Facility", lines, 4, OVERLAY_SEARCH_RESULT);
        delete[] lines;
    }
    
    // Activate find nearest bus matching TransportModule::findNearestBus() output
    void activateFindNearestBus(const std::string& userLocation) {
        if (!busTable || !transportGraph || !nodeCoords) {
            buildErrorOverlay("Error: Transport module not properly initialized!");
            return;
        }
        
        if (userLocation.length() == 0) {
            buildErrorOverlay("Error: User location cannot be empty!");
            return;
        }
        
        // Use same logic as TransportModule::findNearestBus()
        std::string locNorm = Utils::toUpper(userLocation);
        int userVertex = transportGraph->findVertex(locNorm);
        
        // Fuzzy matching (same as text-based system)
        if (userVertex == -1) {
            int graphSize = transportGraph->getNumVertices();
            string bestMatch = "";
            int bestMatchVertex = -1;
            
            for (int i = 0; i < graphSize; i++) {
                string stopName = transportGraph->getVertexName(i);
                string normalizedStop = Utils::toUpper(stopName);
                
                if (normalizedStop.find(locNorm) != string::npos || 
                    locNorm.find(normalizedStop) != string::npos) {
                    bestMatch = stopName;
                    bestMatchVertex = i;
                    break;
                }
            }
            
            if (bestMatchVertex != -1) {
                userVertex = bestMatchVertex;
            }
        }
        
        if (userVertex == -1) {
            buildErrorOverlay("Warning: Location '" + userLocation + "' not found in transport network.");
            // Show available stops sample
            string* lines = new string[12];
            lines[0] = "=== Available Bus Stops (Sample) ===";
            int graphSize = transportGraph->getNumVertices();
            int count = 0;
            for (int i = 0; i < graphSize && count < 10; i++) {
                string stopName = transportGraph->getVertexName(i);
                if (stopName.length() > 0) {
                    lines[count + 1] = "- " + stopName;
                    count++;
                }
            }
            if (graphSize > 10) {
                std::ostringstream oss;
                oss << "... and " << (graphSize - 10) << " more stops.";
                lines[count + 1] = oss.str();
                count++;
            }
            lines[count + 1] = "";
            lines[count + 2] = "Tip: Try entering an exact stop name from the list above.";
            setOverlay("Available Stops", lines, count + 3, OVERLAY_SEARCH_RESULT);
            delete[] lines;
            return;
        }
        
        int n = transportGraph->getNumVertices();
        if (n <= 0) {
            buildErrorOverlay("Error: Graph is empty!");
            return;
        }
        
        int* parent = new int[n];
        double* dist = new double[n];
        if (!parent || !dist) {
            buildErrorOverlay("Error: Memory allocation failed!");
            if (parent) delete[] parent;
            if (dist) delete[] dist;
            return;
        }
        
        transportGraph->dijkstra(userVertex, 0, parent, dist);
        
        // Find closest stop (matching text-based logic)
        int closestStopVertex = -1;
        double closestDistance = 999999.0;
        const double INF = 999999.0;
        
        for (int i = 0; i < n; i++) {
            if (i == userVertex) continue;
            
            string stopName = transportGraph->getVertexName(i);
            if (stopName.length() == 0) continue;
            
            if (dist[i] < closestDistance && dist[i] < INF && dist[i] > 0) {
                closestDistance = dist[i];
                closestStopVertex = i;
            }
        }
        
        delete[] parent;
        delete[] dist;
        
        // Match exact output format from text-based system
        string* lines = new string[4];
        lines[0] = "=== Nearest Bus Stop ===";
        lines[1] = "Your Location: " + userLocation;
        if (closestStopVertex != -1) {
            lines[2] = "Nearest Stop: " + transportGraph->getVertexName(closestStopVertex);
            {
                std::ostringstream oss;
                oss << "Distance: " << closestDistance << " km";
                lines[3] = oss.str();
            }
            setOverlay("Nearest Bus Stop", lines, 4, OVERLAY_SEARCH_RESULT);
            
            // Set pulsing marker
            pulsingMarker.vertexIndex = closestStopVertex;
            pulsingMarker.pulseTime = 0.f;
            pulsingMarker.active = true;
            pulsingMarker.label = "Nearest Stop: " + transportGraph->getVertexName(closestStopVertex);
            pulsingMarker.distance = closestDistance;
            
            // Pan camera
            if (closestStopVertex < nodeCoordCount && nodeCoords[closestStopVertex].hasCoord) {
                mapView.setCenter(nodeCoords[closestStopVertex].x, nodeCoords[closestStopVertex].y);
            }
        } else {
            lines[2] = "No accessible bus stop found via transport network.";
            lines[3] = "Note: Use 'Track Bus' option to find buses.";
            setOverlay("Nearest Bus Stop", lines, 4, OVERLAY_SEARCH_RESULT);
        }
        delete[] lines;
    }
    
    // Activate school bus simulation matching BonusModule::simulateSchoolBusJourney() output
    void activateSchoolBusSimulation(const std::string& busId) {
        if (!busTable) {
            buildErrorOverlay("Error: Bus table not initialized!");
            return;
        }
        
        if (busId.length() == 0) {
            buildErrorOverlay("Error: Bus ID cannot be empty!");
            return;
        }
        
        std::string key = Utils::toUpper(busId);
        Bus* bus = (Bus*)busTable->search(key);
        if (!bus) {
            buildErrorOverlay("Error: Bus '" + busId + "' not found!");
            return;
        }
        
        if (!bus->route || bus->route->isEmpty()) {
            buildErrorOverlay("Error: Bus '" + busId + "' has no route defined!");
            return;
        }
        
        // Show simulation info matching text-based system format
        string* lines = new string[3];
        lines[0] = "=== School Bus Journey Simulation ===";
        lines[1] = "Bus: " + bus->busNo + " (" + bus->company + ")";
        lines[2] = "Starting simulation...";
        setOverlay("School Bus Simulation", lines, 3, OVERLAY_SEARCH_RESULT);
        delete[] lines;
        
        // Reuse regular bus tracking for visualization
        activateBusTracking(busId);
    }
    
    // Activate emergency routing
    void activateEmergencyRouting(const std::string& location) {
        if (!transportGraph || !medModule || !nodeCoords) {
            buildErrorOverlay("Required modules not available.");
            return;
        }
        
        std::string locNorm = Utils::toUpper(location);
        int emergencyVertex = transportGraph->findVertex(locNorm);
        if (emergencyVertex == -1) {
            buildErrorOverlay("Emergency location '" + location + "' not found.");
            return;
        }
        
        // Find nearest hospital (simplified - would use proper hospital finding logic)
        int n = transportGraph->getNumVertices();
        int* parent = new int[n];
        double* dist = new double[n];
        if (!parent || !dist) {
            if (parent) delete[] parent;
            if (dist) delete[] dist;
            return;
        }
        
        transportGraph->dijkstra(emergencyVertex, 0, parent, dist);
        
        // Find hospital vertex
        int hospitalVertex = -1;
        const double INF = 999999.0;
        double minDist = INF;
        
        for (int i = 0; i < n; i++) {
            string name = Utils::toUpper(transportGraph->getVertexName(i));
            if ((name.find("HOSPITAL") != string::npos ||
                 name.find("CLINIC") != string::npos ||
                 name.find("PIMS") != string::npos) &&
                dist[i] < minDist && dist[i] < INF) {
                minDist = dist[i];
                hospitalVertex = i;
            }
        }
        
        if (hospitalVertex == -1) {
            buildErrorOverlay("No accessible hospital found.");
            delete[] parent;
            delete[] dist;
            return;
        }
        
        // Build path from hospital to emergency location
        int* reverseParent = new int[n];
        double* reverseDist = new double[n];
        transportGraph->dijkstra(hospitalVertex, emergencyVertex, reverseParent, reverseDist);
        
        // Reconstruct path
        emergencyRoute.pathVerticesCount = 0;
        int current = emergencyVertex;
        int* tempPath = new int[n];
        int tempCount = 0;
        
        while (current != -1 && tempCount < n) {
            tempPath[tempCount++] = current;
            current = reverseParent[current];
        }
        
        // Reverse to get hospital -> emergency path
        if (emergencyRoute.pathVerticesCapacity < tempCount) {
            if (emergencyRoute.pathVertices) delete[] emergencyRoute.pathVertices;
            emergencyRoute.pathVertices = new int[tempCount];
            emergencyRoute.pathVerticesCapacity = tempCount;
        }
        
        for (int i = 0; i < tempCount; i++) {
            emergencyRoute.pathVertices[i] = tempPath[tempCount - 1 - i];
        }
        emergencyRoute.pathVerticesCount = tempCount;
        
        emergencyRoute.emergencyVertex = emergencyVertex;
        emergencyRoute.hospitalVertex = hospitalVertex;
        emergencyRoute.currentSegment = 0;
        emergencyRoute.t = 0.0f;
        emergencyRoute.currentAngle = 0.0f;
        emergencyRoute.active = true;
        
        delete[] parent;
        delete[] dist;
        delete[] reverseParent;
        delete[] reverseDist;
        delete[] tempPath;
        
        // Show info overlay
        string info = "Emergency Route Activated\n";
        info += "From: " + transportGraph->getVertexName(hospitalVertex) + "\n";
        info += "To: " + location + "\n";
        info += "Distance: " + std::to_string(minDist) + " km";
        buildInfoOverlay("Emergency Routing", info);
    }
    
    // Update emergency route animation
    void updateEmergencyRoute(float dt) {
        if (!emergencyRoute.active || emergencyRoute.pathVerticesCount < 2) return;
        if (!nodeCoords) return;
        
        float speed = 200.f; // Faster than bus for emergency
        
        int fromIndex = emergencyRoute.pathVertices[emergencyRoute.currentSegment];
        int toIndex = emergencyRoute.pathVertices[emergencyRoute.currentSegment + 1];
        
        if (fromIndex < 0 || fromIndex >= nodeCoordCount ||
            toIndex < 0 || toIndex >= nodeCoordCount) {
            emergencyRoute.active = false;
            return;
        }
        
        sf::Vector2f p0(nodeCoords[fromIndex].x, nodeCoords[fromIndex].y);
        sf::Vector2f p1(nodeCoords[toIndex].x, nodeCoords[toIndex].y);
        sf::Vector2f diff = p1 - p0;
        float segLength = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        
        if (segLength <= 1.0f) {
            emergencyRoute.currentSegment++;
            if (emergencyRoute.currentSegment >= emergencyRoute.pathVerticesCount - 1) {
                emergencyRoute.active = false; // Reached destination
                return;
            }
            emergencyRoute.t = 0.0f;
            return;
        }
        
        float targetAngle = std::atan2(diff.y, diff.x) * 180.f / 3.14159265f;
        float rotationSpeed = 360.f;
        float angleDiff = targetAngle - emergencyRoute.currentAngle;
        while (angleDiff > 180.f) angleDiff -= 360.f;
        while (angleDiff < -180.f) angleDiff += 360.f;
        
        float maxRotation = rotationSpeed * dt;
        if (std::abs(angleDiff) > maxRotation) {
            emergencyRoute.currentAngle += (angleDiff > 0 ? maxRotation : -maxRotation);
        } else {
            emergencyRoute.currentAngle = targetAngle;
        }
        
        while (emergencyRoute.currentAngle < 0.f) emergencyRoute.currentAngle += 360.f;
        while (emergencyRoute.currentAngle >= 360.f) emergencyRoute.currentAngle -= 360.f;
        
        float segmentSpeedT = (speed * dt) / segLength;
        emergencyRoute.t += segmentSpeedT;
        if (emergencyRoute.t >= 1.0f) {
            emergencyRoute.t = 0.0f;
            emergencyRoute.currentSegment++;
            if (emergencyRoute.currentSegment >= emergencyRoute.pathVerticesCount - 1) {
                emergencyRoute.active = false;
            }
        }
    }
    
    // Handle airport/rail integration
    void handleAirportRailIntegration() {
        if (!transportGraph || !nodeCoords) {
            buildErrorOverlay("Transport graph not available.");
            return;
        }
        
        // Find airport/rail nodes and pan camera to them
        int n = transportGraph->getNumVertices();
        float centerX = 0.f, centerY = 0.f;
        int count = 0;
        
        for (int i = 0; i < n; i++) {
            string name = Utils::toUpper(transportGraph->getVertexName(i));
            if (name.find("AIRPORT") != string::npos ||
                name.find("RAIL") != string::npos ||
                name.find("STATION") != string::npos) {
                if (nodeCoords[i].hasCoord) {
                    centerX += nodeCoords[i].x;
                    centerY += nodeCoords[i].y;
                    count++;
                }
            }
        }
        
        if (count > 0) {
            centerX /= count;
            centerY /= count;
            // Pan camera to center
            mapView.setCenter(centerX, centerY);
            buildInfoOverlay("Airport/Rail Integration", 
                            "Camera panned to show " + std::to_string(count) + " transport hubs.");
        } else {
            buildInfoOverlay("Airport/Rail Integration", 
                            "No airport or rail stations found in the network.");
        }
    }
    
    // Handle traffic congestion analyzer
    void handleTrafficCongestion() {
        if (!transportGraph || !busTable) {
            buildErrorOverlay("Transport data not available.");
            return;
        }
        
        BonusModule bonus;
        stringstream ss;
        streambuf* oldCout = cout.rdbuf();
        cout.rdbuf(ss.rdbuf());
        
        bonus.analyzeTrafficCongestion(transportGraph, busTable);
        
        cout.rdbuf(oldCout);
        string output = ss.str();
        
        // Split into lines
        string* lines = new string[50];
        int lineCount = 0;
        string currentLine = "";
        for (int i = 0; i < output.length() && lineCount < 49; i++) {
            if (output[i] == '\n') {
                if (currentLine.length() > 0) {
                    lines[lineCount++] = currentLine;
                    currentLine = "";
                }
            } else {
                currentLine += output[i];
            }
        }
        if (currentLine.length() > 0 && lineCount < 49) {
            lines[lineCount++] = currentLine;
        }
        
        setOverlay("Traffic Congestion Analysis", lines, lineCount, OVERLAY_INFO);
        delete[] lines;
    }
    
    // Handle resource allocation optimizer
    void handleResourceAllocation() {
        if (!transportGraph || !popModule || !pubModule) {
            buildErrorOverlay("Required modules not available.");
            return;
        }
        
        NaryTree* populationTree = popModule->getTree();
        if (!populationTree) {
            buildErrorOverlay("Population tree not available.");
            return;
        }
        
        BonusModule bonus;
        stringstream ss;
        streambuf* oldCout = cout.rdbuf();
        cout.rdbuf(ss.rdbuf());
        
        bonus.optimizeResourceAllocation(transportGraph, populationTree, pubModule);
        
        cout.rdbuf(oldCout);
        string output = ss.str();
        
        string* lines = new string[50];
        int lineCount = 0;
        string currentLine = "";
        for (int i = 0; i < output.length() && lineCount < 49; i++) {
            if (output[i] == '\n') {
                if (currentLine.length() > 0) {
                    lines[lineCount++] = currentLine;
                    currentLine = "";
                }
            } else {
                currentLine += output[i];
            }
        }
        if (currentLine.length() > 0 && lineCount < 49) {
            lines[lineCount++] = currentLine;
        }
        
        setOverlay("Resource Allocation Optimizer", lines, lineCount, OVERLAY_INFO);
        delete[] lines;
    }
    
    // Handle emergency response time calculator
    void activateResponseTimeCalculator(const string& location) {
        if (!transportGraph || !medModule) {
            buildErrorOverlay("Required modules not available.");
            return;
        }
        
        HospitalMaxHeap* medicalHeap = medModule->getHeap();
        if (!medicalHeap) {
            buildErrorOverlay("Medical heap not available.");
            return;
        }
        
        BonusModule bonus;
        stringstream ss;
        streambuf* oldCout = cout.rdbuf();
        cout.rdbuf(ss.rdbuf());
        
        bonus.calculateEmergencyResponseTime(transportGraph, medicalHeap, location);
        
        cout.rdbuf(oldCout);
        string output = ss.str();
        
        string* lines = new string[50];
        int lineCount = 0;
        string currentLine = "";
        for (int i = 0; i < output.length() && lineCount < 49; i++) {
            if (output[i] == '\n') {
                if (currentLine.length() > 0) {
                    lines[lineCount++] = currentLine;
                    currentLine = "";
                }
            } else {
                currentLine += output[i];
            }
        }
        if (currentLine.length() > 0 && lineCount < 49) {
            lines[lineCount++] = currentLine;
        }
        
        setOverlay("Emergency Response Time", lines, lineCount, OVERLAY_INFO);
        delete[] lines;
    }
    
    // Handle city statistics dashboard
    void handleCityStatistics() {
        if (!transportGraph) {
            buildErrorOverlay("Transport data not available.");
            return;
        }
        
        BonusModule bonus;
        stringstream ss;
        streambuf* oldCout = cout.rdbuf();
        cout.rdbuf(ss.rdbuf());
        
        NaryTree* populationTree = (popModule) ? popModule->getTree() : nullptr;
        
        bonus.displayCityStatistics(transportGraph, busTable, populationTree, 
                                   eduModule, medModule, 
                                   commModule, pubModule);
        
        cout.rdbuf(oldCout);
        string output = ss.str();
        
        string* lines = new string[50];
        int lineCount = 0;
        string currentLine = "";
        for (int i = 0; i < output.length() && lineCount < 49; i++) {
            if (output[i] == '\n') {
                if (currentLine.length() > 0) {
                    lines[lineCount++] = currentLine;
                    currentLine = "";
                }
            } else {
                currentLine += output[i];
            }
        }
        if (currentLine.length() > 0 && lineCount < 49) {
            lines[lineCount++] = currentLine;
        }
        
        setOverlay("City Statistics Dashboard", lines, lineCount, OVERLAY_INFO);
        delete[] lines;
    }
    
    // Handle route efficiency analyzer
    void handleRouteEfficiency() {
        if (!transportGraph || !busTable) {
            buildErrorOverlay("Transport data not available.");
            return;
        }
        
        BonusModule bonus;
        stringstream ss;
        streambuf* oldCout = cout.rdbuf();
        cout.rdbuf(ss.rdbuf());
        
        bonus.analyzeRouteEfficiency(busTable, transportGraph);
        
        cout.rdbuf(oldCout);
        string output = ss.str();
        
        string* lines = new string[50];
        int lineCount = 0;
        string currentLine = "";
        for (int i = 0; i < output.length() && lineCount < 49; i++) {
            if (output[i] == '\n') {
                if (currentLine.length() > 0) {
                    lines[lineCount++] = currentLine;
                    currentLine = "";
                }
            } else {
                currentLine += output[i];
            }
        }
        if (currentLine.length() > 0 && lineCount < 49) {
            lines[lineCount++] = currentLine;
        }
        
        setOverlay("Route Efficiency Analyzer", lines, lineCount, OVERLAY_INFO);
        delete[] lines;
    }
    
    // Handle service coverage analyzer
    void handleServiceCoverage() {
        if (!transportGraph || !popModule) {
            buildErrorOverlay("Required modules not available.");
            return;
        }
        
        NaryTree* populationTree = popModule->getTree();
        if (!populationTree) {
            buildErrorOverlay("Population tree not available.");
            return;
        }
        
        BonusModule bonus;
        stringstream ss;
        streambuf* oldCout = cout.rdbuf();
        cout.rdbuf(ss.rdbuf());
        
        bonus.analyzeServiceCoverage(transportGraph, populationTree, 
                                    medModule, eduModule, 
                                    pubModule);
        
        cout.rdbuf(oldCout);
        string output = ss.str();
        
        string* lines = new string[50];
        int lineCount = 0;
        string currentLine = "";
        for (int i = 0; i < output.length() && lineCount < 49; i++) {
            if (output[i] == '\n') {
                if (currentLine.length() > 0) {
                    lines[lineCount++] = currentLine;
                    currentLine = "";
                }
            } else {
                currentLine += output[i];
            }
        }
        if (currentLine.length() > 0 && lineCount < 49) {
            lines[lineCount++] = currentLine;
        }
        
        setOverlay("Service Coverage Analyzer", lines, lineCount, OVERLAY_INFO);
        delete[] lines;
    }
    
    // Build traffic congestion data for visualization
    void buildTrafficCongestionData() {
        if (!transportGraph || !busTable || !nodeCoords) return;
        
        // Clear old data
        if (trafficEdges) {
            delete[] trafficEdges;
            trafficEdges = nullptr;
        }
        trafficEdgesCount = 0;
        trafficEdgesCapacity = 0;
        
        // Analyze traffic on each edge
        int n = transportGraph->getNumVertices();
        int maxEdges = n * 10; // Estimate max edges
        trafficEdges = new TrafficEdge[maxEdges];
        trafficEdgesCapacity = maxEdges;
        
        // Get all buses from hash table
        int busCount = busTable->getSize();
        int safeBusCount = (busCount > 0) ? busCount : 0;
        void** allBuses = new void*[safeBusCount];
        int actualBusCount = 0;
        busTable->getAllValues(allBuses, actualBusCount);
        
        // Ensure we don't exceed allocated size
        if (actualBusCount > safeBusCount) actualBusCount = safeBusCount;
        if (actualBusCount < 0) actualBusCount = 0;
        
        // Count buses using each edge
        for (int i = 0; i < n; i++) {
            GraphNode* adj = transportGraph->adjList[i];
            while (adj) {
                int j = adj->vertex;
                if (i < j && j < n && j < nodeCoordCount) {
                    int edgeBusCount = 0;
                    
                    // Count buses that use this edge
                    for (int b = 0; b < actualBusCount && b < safeBusCount; b++) {
                        if (!allBuses[b]) continue; // Skip null pointers
                        Bus* bus = (Bus*)allBuses[b];
                        if (bus && bus->route) {
                            StringNode* routeNode = bus->route->getHead();
                            int prevVertex = -1;
                            while (routeNode) {
                                string stopNameNorm = Utils::toUpper(routeNode->data);
                                int v = transportGraph->findVertex(stopNameNorm);
                                if (v != -1) {
                                    if (prevVertex != -1 && 
                                        ((prevVertex == i && v == j) || (prevVertex == j && v == i))) {
                                        edgeBusCount++;
                                        break;
                                    }
                                    prevVertex = v;
                                }
                                routeNode = routeNode->next;
                            }
                        }
                    }
                    
                    // Calculate congestion level (0.0 to 1.0)
                    float congestion = std::min(1.0f, edgeBusCount / 5.0f); // Normalize to 5 buses max
                    
                    if (trafficEdgesCount < trafficEdgesCapacity) {
                        trafficEdges[trafficEdgesCount].from = i;
                        trafficEdges[trafficEdgesCount].to = j;
                        trafficEdges[trafficEdgesCount].congestionLevel = congestion;
                        trafficEdgesCount++;
                    }
                }
                adj = adj->next;
            }
        }
        
        delete[] allBuses;
    }
    
    // Build resource allocation data for visualization
    void buildResourceAllocationData() {
        if (!popModule || !nodeCoords) return;
        
        // Clear old data
        if (resourceAreas) {
            delete[] resourceAreas;
            resourceAreas = nullptr;
        }
        resourceAreasCount = 0;
        resourceAreasCapacity = 0;
        
        // Get sector population data
        if (sectorPopulations && sectorPopulationsCount > 0) {
            resourceAreasCapacity = sectorPopulationsCount;
            resourceAreas = new ResourceArea[resourceAreasCapacity];
            
            for (int i = 0; i < sectorPopulationsCount; i++) {
                resourceAreas[i].sectorName = sectorPopulations[i].sectorName;
                resourceAreas[i].centerX = sectorPopulations[i].centerX;
                resourceAreas[i].centerY = sectorPopulations[i].centerY;
                resourceAreas[i].radius = 200.f; // Base radius
                // Priority based on population (higher population = higher priority)
                resourceAreas[i].priority = std::min(5, 1 + (sectorPopulations[i].population / 1000));
                resourceAreasCount++;
            }
        }
    }
    
    // Build route efficiency data for visualization
    void buildRouteEfficiencyData() {
        if (!transportGraph || !busTable || !nodeCoords) return;
        
        // Clear old data
        if (routeEfficiencies) {
            delete[] routeEfficiencies;
            routeEfficiencies = nullptr;
        }
        routeEfficienciesCount = 0;
        routeEfficienciesCapacity = 0;
        
        // Analyze route efficiency
        int n = transportGraph->getNumVertices();
        routeEfficienciesCapacity = n * 10;
        routeEfficiencies = new RouteEfficiency[routeEfficienciesCapacity];
        
        // Calculate efficiency for each edge based on distance vs direct distance
        for (int i = 0; i < n; i++) {
            GraphNode* adj = transportGraph->adjList[i];
            while (adj) {
                int j = adj->vertex;
                if (i < j && j < n && j < nodeCoordCount &&
                    nodeCoords[i].hasCoord && nodeCoords[j].hasCoord) {
                    
                    float directDist = std::sqrt(
                        (nodeCoords[j].x - nodeCoords[i].x) * (nodeCoords[j].x - nodeCoords[i].x) +
                        (nodeCoords[j].y - nodeCoords[i].y) * (nodeCoords[j].y - nodeCoords[i].y)
                    );
                    
                    // Efficiency = direct distance / actual edge weight
                    // Higher efficiency = shorter path relative to direct distance
                    float efficiency = (directDist > 0.1f) ? 
                        std::min(1.0f, static_cast<float>(adj->weight) / directDist) : 1.0f;
                    
                    if (routeEfficienciesCount < routeEfficienciesCapacity) {
                        routeEfficiencies[routeEfficienciesCount].from = i;
                        routeEfficiencies[routeEfficienciesCount].to = j;
                        routeEfficiencies[routeEfficienciesCount].efficiency = efficiency;
                        routeEfficiencies[routeEfficienciesCount].isEfficient = efficiency > 0.7f;
                        routeEfficienciesCount++;
                    }
                }
                adj = adj->next;
            }
        }
    }
    
    // Build service coverage data for visualization
    void buildServiceCoverageData() {
        if (!transportGraph || !nodeCoords) return;
        
        // Clear old data
        if (coverageAreas) {
            delete[] coverageAreas;
            coverageAreas = nullptr;
        }
        coverageAreasCount = 0;
        coverageAreasCapacity = 0;
        
        // Find facilities and their coverage
        int n = transportGraph->getNumVertices();
        coverageAreasCapacity = n;
        coverageAreas = new CoverageArea[coverageAreasCapacity];
        
        for (int i = 0; i < n && i < nodeCoordCount; i++) {
            if (!nodeCoords[i].hasCoord) continue;
            
            string stopName = transportGraph->getVertexName(i);
            string nameUpper = Utils::toUpper(stopName);
            
            // Check if this is a facility
            if (nameUpper.find("HOSPITAL") != string::npos ||
                nameUpper.find("PIMS") != string::npos) {
                coverageAreas[coverageAreasCount].facilityType = "hospital";
                coverageAreas[coverageAreasCount].centerX = nodeCoords[i].x;
                coverageAreas[coverageAreasCount].centerY = nodeCoords[i].y;
                coverageAreas[coverageAreasCount].coverageRadius = 500.f;
                coverageAreas[coverageAreasCount].isCovered = true;
                coverageAreasCount++;
            } else if (nameUpper.find("SCHOOL") != string::npos ||
                       nameUpper.find("BEACONHOUSE") != string::npos) {
                coverageAreas[coverageAreasCount].facilityType = "school";
                coverageAreas[coverageAreasCount].centerX = nodeCoords[i].x;
                coverageAreas[coverageAreasCount].centerY = nodeCoords[i].y;
                coverageAreas[coverageAreasCount].coverageRadius = 400.f;
                coverageAreas[coverageAreasCount].isCovered = true;
                coverageAreasCount++;
            } else if (nameUpper.find("FACILITY") != string::npos ||
                       nameUpper.find("MARKAZ") != string::npos) {
                coverageAreas[coverageAreasCount].facilityType = "facility";
                coverageAreas[coverageAreasCount].centerX = nodeCoords[i].x;
                coverageAreas[coverageAreasCount].centerY = nodeCoords[i].y;
                coverageAreas[coverageAreasCount].coverageRadius = 300.f;
                coverageAreas[coverageAreasCount].isCovered = true;
                coverageAreasCount++;
            }
        }
    }
    
    // Draw traffic congestion visualization
    void drawTrafficCongestion() {
        if (trafficAlpha <= 0.0f || !trafficEdges || trafficEdgesCount == 0 || !nodeCoords) return;
        
        // Pulse effect for breathing animation
        float pulse = 0.9f + 0.1f * std::sin(visualizationPulseTime);
        
        for (int i = 0; i < trafficEdgesCount; i++) {
            int from = trafficEdges[i].from;
            int to = trafficEdges[i].to;
            
            if (from < 0 || from >= nodeCoordCount || to < 0 || to >= nodeCoordCount ||
                !nodeCoords[from].hasCoord || !nodeCoords[to].hasCoord) continue;
            
            float x1 = nodeCoords[from].x;
            float y1 = nodeCoords[from].y;
            float x2 = nodeCoords[to].x;
            float y2 = nodeCoords[to].y;
            
            float dx = x2 - x1;
            float dy = y2 - y1;
            float length = std::sqrt(dx * dx + dy * dy);
            if (length < 1.0f) continue;
            
            float angle = std::atan2(dy, dx) * 180.f / 3.14159265f;
            float congestion = trafficEdges[i].congestionLevel;
            
            // Color: Green (low) -> Yellow -> Orange -> Red (high)
            sf::Uint8 r = static_cast<sf::Uint8>(congestion * 255);
            sf::Uint8 g = static_cast<sf::Uint8>((1.0f - congestion) * 255);
            sf::Uint8 b = 0;
            float lineWidth = (4.f + congestion * 4.f) * pulse; // Thicker for more congestion with pulse
            sf::Uint8 alpha = static_cast<sf::Uint8>(180 * trafficAlpha * pulse);
            
            sf::RectangleShape line(sf::Vector2f(length, lineWidth));
            line.setOrigin(0.f, lineWidth / 2.f);
            line.setPosition(x1, y1);
            line.setRotation(angle);
            line.setFillColor(sf::Color(r, g, b, alpha));
            window->draw(line);
        }
    }
    
    // Draw resource allocation visualization
    void drawResourceAllocation() {
        if (resourceAlpha <= 0.0f || !resourceAreas || resourceAreasCount == 0) return;
        
        // Pulse effect for breathing animation
        float pulse = 0.95f + 0.05f * std::sin(visualizationPulseTime);
        
        for (int i = 0; i < resourceAreasCount; i++) {
            float x = resourceAreas[i].centerX;
            float y = resourceAreas[i].centerY;
            float radius = resourceAreas[i].radius * pulse; // Pulsing radius
            int priority = resourceAreas[i].priority;
            
            // Color based on priority: Green (low) -> Yellow -> Orange -> Red (high)
            sf::Color color;
            if (priority <= 1) color = sf::Color(100, 255, 100, static_cast<sf::Uint8>(100 * resourceAlpha));
            else if (priority == 2) color = sf::Color(200, 255, 100, static_cast<sf::Uint8>(120 * resourceAlpha));
            else if (priority == 3) color = sf::Color(255, 200, 100, static_cast<sf::Uint8>(140 * resourceAlpha));
            else if (priority == 4) color = sf::Color(255, 150, 50, static_cast<sf::Uint8>(160 * resourceAlpha));
            else color = sf::Color(255, 50, 50, static_cast<sf::Uint8>(180 * resourceAlpha));
            
            // Draw circle with animated radius
            sf::CircleShape circle(radius);
            circle.setPosition(x - radius, y - radius);
            circle.setFillColor(color);
            sf::Uint8 outlineAlpha = static_cast<sf::Uint8>(255 * resourceAlpha);
            circle.setOutlineColor(sf::Color(color.r, color.g, color.b, outlineAlpha));
            circle.setOutlineThickness(2.f);
            window->draw(circle);
        }
    }
    
    // Draw route efficiency visualization
    void drawRouteEfficiency() {
        if (routeAlpha <= 0.0f || !routeEfficiencies || routeEfficienciesCount == 0 || !nodeCoords) return;
        
        // Pulse effect for breathing animation
        float pulse = 0.9f + 0.1f * std::sin(visualizationPulseTime);
        
        for (int i = 0; i < routeEfficienciesCount; i++) {
            int from = routeEfficiencies[i].from;
            int to = routeEfficiencies[i].to;
            
            if (from < 0 || from >= nodeCoordCount || to < 0 || to >= nodeCoordCount ||
                !nodeCoords[from].hasCoord || !nodeCoords[to].hasCoord) continue;
            
            float x1 = nodeCoords[from].x;
            float y1 = nodeCoords[from].y;
            float x2 = nodeCoords[to].x;
            float y2 = nodeCoords[to].y;
            
            float dx = x2 - x1;
            float dy = y2 - y1;
            float length = std::sqrt(dx * dx + dy * dy);
            if (length < 1.0f) continue;
            
            float angle = std::atan2(dy, dx) * 180.f / 3.14159265f;
            float efficiency = routeEfficiencies[i].efficiency;
            
            // Color: Red (inefficient) -> Yellow -> Green (efficient)
            sf::Uint8 r = static_cast<sf::Uint8>((1.0f - efficiency) * 255);
            sf::Uint8 g = static_cast<sf::Uint8>(efficiency * 255);
            sf::Uint8 b = 0;
            sf::Uint8 alpha = static_cast<sf::Uint8>(200 * routeAlpha * pulse);
            
            sf::RectangleShape line(sf::Vector2f(length, 3.f * pulse));
            line.setOrigin(0.f, 1.5f * pulse);
            line.setPosition(x1, y1);
            line.setRotation(angle);
            line.setFillColor(sf::Color(r, g, b, alpha));
            window->draw(line);
        }
    }
    
    // Draw service coverage visualization
    void drawServiceCoverage() {
        if (serviceAlpha <= 0.0f || !coverageAreas || coverageAreasCount == 0) return;
        
        // Pulse effect for breathing animation
        float pulse = 0.95f + 0.05f * std::sin(visualizationPulseTime);
        
        for (int i = 0; i < coverageAreasCount; i++) {
            float x = coverageAreas[i].centerX;
            float y = coverageAreas[i].centerY;
            float radius = coverageAreas[i].coverageRadius * pulse; // Pulsing radius
            string facilityType = coverageAreas[i].facilityType;
            
            // Color based on facility type
            sf::Color color;
            if (facilityType == "hospital") {
                color = sf::Color(255, 100, 100, static_cast<sf::Uint8>(80 * serviceAlpha)); // Red tint
            } else if (facilityType == "school") {
                color = sf::Color(100, 200, 255, static_cast<sf::Uint8>(80 * serviceAlpha)); // Blue tint
            } else {
                color = sf::Color(100, 255, 100, static_cast<sf::Uint8>(80 * serviceAlpha)); // Green tint
            }
            
            // Draw coverage circle with animated radius
            sf::CircleShape circle(radius);
            circle.setPosition(x - radius, y - radius);
            circle.setFillColor(color);
            sf::Uint8 outlineAlpha = static_cast<sf::Uint8>(200 * serviceAlpha);
            circle.setOutlineColor(sf::Color(color.r, color.g, color.b, outlineAlpha));
            circle.setOutlineThickness(2.f);
            window->draw(circle);
        }
    }
    
    // Draw airport/rail integration visualization
    void drawAirportRailIntegration() {
        if (airportAlpha <= 0.0f || !transportGraph || !nodeCoords) return;
        
        int n = transportGraph->getNumVertices();
        
        // Pulse effect for breathing animation
        float pulse = 0.9f + 0.1f * std::sin(visualizationPulseTime);
        
        // Find airport and rail stations
        for (int i = 0; i < n && i < nodeCoordCount; i++) {
            if (!nodeCoords[i].hasCoord) continue;
            
            string stopName = transportGraph->getVertexName(i);
            string nameUpper = Utils::toUpper(stopName);
            
            if (nameUpper.find("AIRPORT") != string::npos ||
                nameUpper.find("RAIL") != string::npos ||
                nameUpper.find("STATION") != string::npos ||
                nameUpper.find("TERMINAL") != string::npos) {
                
                float x = nodeCoords[i].x;
                float y = nodeCoords[i].y;
                
                // Draw integration marker with pulsing effect
                float markerRadius = 30.f * pulse;
                sf::CircleShape marker(markerRadius);
                marker.setPosition(x - markerRadius, y - markerRadius);
                sf::Uint8 markerAlpha = static_cast<sf::Uint8>(200 * airportAlpha * pulse);
                marker.setFillColor(sf::Color(255, 200, 0, markerAlpha));
                sf::Uint8 outlineAlpha = static_cast<sf::Uint8>(255 * airportAlpha);
                marker.setOutlineColor(sf::Color(255, 255, 255, outlineAlpha));
                marker.setOutlineThickness(3.f);
                window->draw(marker);
                
                // Draw connection lines to nearby stops
                GraphNode* adj = transportGraph->adjList[i];
                while (adj) {
                    int j = adj->vertex;
                    if (j >= 0 && j < n && j < nodeCoordCount && nodeCoords[j].hasCoord) {
                        float x2 = nodeCoords[j].x;
                        float y2 = nodeCoords[j].y;
                        
                        sf::Uint8 lineAlpha = static_cast<sf::Uint8>(150 * airportAlpha);
                        sf::Vertex line[] = {
                            sf::Vertex(sf::Vector2f(x, y), sf::Color(255, 200, 0, lineAlpha)),
                            sf::Vertex(sf::Vector2f(x2, y2), sf::Color(255, 200, 0, lineAlpha))
                        };
                        window->draw(line, 2, sf::Lines);
                    }
                    adj = adj->next;
                }
            }
        }
    }

    // Draw ID Card style display for citizen search
    // Horizontal flex layout: Left (profile picture) | Right (information grid)
    void drawIDCardDisplay(float panelX, float panelY, float panelWidth, float panelHeight, 
                          float contentX, float startY) {
        // ID Card background (white/light colored card)
        float cardWidth = panelWidth * 0.85f;
        float cardHeight = panelHeight * 0.7f;
        float cardX = panelX + (panelWidth - cardWidth) / 2.f;
        float cardY = panelY + 60.f;
        
        // Apply overlay alpha
        sf::Uint8 cardAlpha = static_cast<sf::Uint8>(255 * overlayAlpha);
        
        // Card shadow
        sf::RectangleShape shadow(sf::Vector2f(cardWidth + 4.f, cardHeight + 4.f));
        shadow.setPosition(cardX + 2.f, cardY + 2.f);
        shadow.setFillColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(100 * overlayAlpha)));
        window->draw(shadow);
        
        // Main card (parchment-colored like Stardew Valley)
        sf::RectangleShape card(sf::Vector2f(cardWidth, cardHeight));
        card.setPosition(cardX, cardY);
        card.setFillColor(sf::Color(242, 227, 182, cardAlpha)); // Warm parchment (#f2e3b6)
        sf::Color brownBorder(139, 90, 43, cardAlpha); // Pixel-art brown
        card.setOutlineColor(brownBorder);
        card.setOutlineThickness(8.f); // Thick pixel-art border
        window->draw(card);
        
        // Header bar (darker parchment tone)
        float headerHeight = 50.f;
        sf::RectangleShape headerBar(sf::Vector2f(cardWidth, headerHeight));
        headerBar.setPosition(cardX, cardY);
        headerBar.setFillColor(sf::Color(200, 180, 140, cardAlpha)); // Darker parchment for header
        headerBar.setOutlineColor(brownBorder);
        headerBar.setOutlineThickness(8.f);
        window->draw(headerBar);
        
        // Header text (pixel font, dark brown)
        if (overlayContent.linesCount > 0) {
            sf::Text headerText;
            headerText.setFont(uiFont);
            headerText.setCharacterSize(24);
            headerText.setStyle(sf::Text::Bold);
            headerText.setFillColor(sf::Color(80, 50, 20, cardAlpha)); // Dark brown text
            headerText.setString(overlayContent.lines[0]);
            sf::FloatRect headerBounds = headerText.getLocalBounds();
            float headerTextX = cardX + (cardWidth - headerBounds.width) / 2.f - headerBounds.left;
            float headerTextY = cardY + (headerHeight - headerBounds.height) / 2.f - headerBounds.top;
            headerText.setPosition(headerTextX, headerTextY);
            window->draw(headerText);
        }
        
        // HORIZONTAL FLEX LAYOUT: Left Column (Profile Picture) | Right Column (Information Grid)
        float contentStartY = cardY + headerHeight + 20.f;
        float leftColumnX = cardX + 20.f;
        float leftColumnY = contentStartY;
        float profileSize = 100.f; // Fixed 100x100px profile picture
        float gapBetweenColumns = 30.f; // Gap between left and right columns
        float rightColumnX = leftColumnX + profileSize + gapBetweenColumns;
        
        // LEFT COLUMN: Profile Picture Placeholder
        float profileX = leftColumnX;
        float profileY = leftColumnY;
        
            // Profile picture background/container (parchment theme)
            sf::RectangleShape profileContainer(sf::Vector2f(profileSize, profileSize));
            profileContainer.setPosition(profileX, profileY);
            profileContainer.setFillColor(sf::Color(232, 212, 165, cardAlpha)); // Parchment background
            // Reuse existing brownBorder variable from outer scope
            profileContainer.setOutlineColor(brownBorder);
            profileContainer.setOutlineThickness(4.f); // Pixel-art border
            window->draw(profileContainer);
        
        // Profile picture placeholder (pixel art person icon - simple rectangle with head)
        // Draw a simple person silhouette
        sf::CircleShape head(20.f);
        head.setPosition(profileX + (profileSize - 40.f) / 2.f, profileY + 10.f);
        head.setFillColor(sf::Color(180, 180, 190, cardAlpha));
        head.setOutlineColor(sf::Color(120, 120, 130, cardAlpha));
        head.setOutlineThickness(1.f);
        window->draw(head);
        
        // Body (rectangle)
        sf::RectangleShape body(sf::Vector2f(30.f, 40.f));
        body.setPosition(profileX + (profileSize - 30.f) / 2.f, profileY + 50.f);
        body.setFillColor(sf::Color(180, 180, 190, cardAlpha));
        body.setOutlineColor(sf::Color(120, 120, 130, cardAlpha));
        body.setOutlineThickness(1.f);
        window->draw(body);
        
        // RIGHT COLUMN: Information Grid (Labels, Separators, Values)
        float rightColumnY = contentStartY;
        float gridRowHeight = 50.f * overlayContentZoom; // Apply zoom to row height
        float labelColumnWidth = 120.f; // Fixed width for label column
        float separatorColumnWidth = 10.f; // Width for separator ":"
        float valueColumnX = rightColumnX + labelColumnWidth + separatorColumnWidth;
        float availableValueWidth = cardWidth - (valueColumnX - cardX) - 20.f; // Available width for value text
        
        // Parse and draw each field with grid alignment
        for (int i = 1; i < overlayContent.linesCount; i++) {
            std::string line = overlayContent.lines[i];
            size_t colonPos = line.find(':');
            
            if (colonPos != std::string::npos) {
                std::string label = line.substr(0, colonPos);
                std::string value = line.substr(colonPos + 1);
                
                // Make NAME field slightly larger and distinct (apply zoom)
                unsigned int labelSize = static_cast<unsigned int>((label == "NAME" ? 36 : 32) * overlayContentZoom);
                unsigned int valueSize = static_cast<unsigned int>((label == "NAME" ? 36 : 32) * overlayContentZoom);
                
                float rowY = rightColumnY + (i - 1) * gridRowHeight;
                
                // Column 1: Label (left-aligned in label column) - pixel font, dark brown
                sf::Text labelText;
                labelText.setFont(uiFont);
                labelText.setCharacterSize(labelSize);
                labelText.setStyle(sf::Text::Bold);
                labelText.setFillColor(sf::Color(80, 50, 20, cardAlpha)); // Dark brown text
                labelText.setString(label);
                labelText.setPosition(rightColumnX, rowY);
                window->draw(labelText);
                
                // Column 2: Separator ":"
                sf::Text separatorText;
                separatorText.setFont(uiFont);
                separatorText.setCharacterSize(valueSize);
                separatorText.setFillColor(sf::Color(80, 50, 20, cardAlpha)); // Dark brown
                separatorText.setString(":");
                // Position separator right after label
                sf::FloatRect labelBounds = labelText.getLocalBounds();
                float separatorX = rightColumnX + labelBounds.width + 5.f;
                separatorText.setPosition(separatorX, rowY);
                window->draw(separatorText);
                
                // Column 3: Value (aligned after separator) - pixel font with wrapping
                sf::Text valueText;
                valueText.setFont(uiFont);
                valueText.setCharacterSize(valueSize);
                valueText.setFillColor(sf::Color(60, 40, 20, cardAlpha)); // Slightly lighter brown
                
                // Wrap value text if it exceeds available width
                std::string displayValue = value;
                valueText.setString(displayValue);
                sf::FloatRect valueBounds = valueText.getLocalBounds();
                
                if (valueBounds.width > availableValueWidth && value.length() > 0) {
                    displayValue = "";
                    std::string currentLine = "";
                    std::istringstream iss(value);
                    std::string word;
                    
                    while (iss >> word) {
                        std::string testLine = currentLine.empty() ? word : currentLine + " " + word;
                        valueText.setString(testLine);
                        sf::FloatRect testBounds = valueText.getLocalBounds();
                        
                        if (testBounds.width > availableValueWidth && !currentLine.empty()) {
                            displayValue += currentLine + "\n";
                            currentLine = word;
                        } else {
                            currentLine = testLine;
                        }
                    }
                    if (!currentLine.empty()) {
                        displayValue += currentLine;
                    }
                }
                
                valueText.setString(displayValue);
                // Position value after separator with small gap
                float valueX = separatorX + 15.f;
                valueText.setPosition(valueX, rowY);
                window->draw(valueText);
            }
        }
        
        // Decorative border line below header (brown pixel-art style)
        sf::RectangleShape borderLine1(sf::Vector2f(cardWidth - 20.f, 2.f));
        borderLine1.setPosition(cardX + 10.f, cardY + headerHeight + 10.f);
        borderLine1.setFillColor(sf::Color(139, 90, 43, cardAlpha)); // Brown border
        window->draw(borderLine1);
    }
    
    // Draw school logos display with horizontal flex row layout
    void drawSchoolLogosDisplay(float contentX, float startY, float lineHeight, float panelWidth, float panelX) {
        // Fixed dimensions for horizontal card layout
        float logoSize = 80.f;  // Fixed width/height for image container (left column)
        float cardGap = 20.f;   // Gap between image and text
        float cardSpacing = 30.f; // Vertical spacing between school cards
        float cardPadding = 10.f; // Padding inside each card
        
        // Parse school data from lines
        struct SchoolData {
            std::string name;
            std::string sector;
            std::string rating;
            std::string subjects;
            sf::Texture* texture;
            sf::Sprite* sprite;
            bool valid;
            
            // Constructor to initialize members
            SchoolData() : texture(nullptr), sprite(nullptr), valid(false) {}
        };
        
        SchoolData* schools = nullptr;
        int schoolCount = 0;
        int maxSchools = 10;
        
        // First pass: Parse school data from lines
        int currentSchoolIndex = -1;
        for (int i = 0; i < overlayContent.linesCount; ++i) {
            // Skip header line
            if (i == 0 && overlayContent.lines[i].find("===") != std::string::npos) {
                continue;
            }
            
            // Check if this is a school entry header (e.g., "1. School Name")
            bool isSchoolEntry = (overlayContent.lines[i].length() > 2 && 
                                 overlayContent.lines[i][0] >= '1' && overlayContent.lines[i][0] <= '9' &&
                                 overlayContent.lines[i][1] == '.' && overlayContent.lines[i][2] == ' ');
            
            if (isSchoolEntry) {
                // Initialize new school entry
                if (schools == nullptr) {
                    schools = new SchoolData[maxSchools];
                    for (int j = 0; j < maxSchools; j++) {
                        schools[j].texture = nullptr;
                        schools[j].sprite = nullptr;
                        schools[j].valid = false;
                    }
                }
                
                currentSchoolIndex++;
                if (currentSchoolIndex >= maxSchools) break;
                
                // Extract school name (remove "1. " prefix)
                std::string line = overlayContent.lines[i];
                size_t dotPos = line.find(". ");
                if (dotPos != std::string::npos && dotPos + 2 < line.length()) {
                    schools[currentSchoolIndex].name = Utils::trim(line.substr(dotPos + 2));
                } else {
                    schools[currentSchoolIndex].name = Utils::trim(line);
                }
                
                // Load school logo - try from stored paths first, then fallback to school name
                schools[currentSchoolIndex].texture = new sf::Texture();
                std::string imagePath;
                
                // First try: use stored image path if available
                if (currentSchoolIndex < overlayContent.imageCount && 
                    overlayContent.imagePaths && 
                    overlayContent.imagePaths[currentSchoolIndex].length() > 0) {
                    imagePath = overlayContent.imagePaths[currentSchoolIndex];
                } else {
                    // Fallback: generate path from school name
                    imagePath = getSchoolLogoPath(schools[currentSchoolIndex].name);
                }
                
                // Try loading the image - try multiple path formats
                // Extract filename for use in multiple attempts
                std::string filename = imagePath;
                size_t lastSlash = imagePath.find_last_of("\\/");
                if (lastSlash != std::string::npos && lastSlash + 1 < imagePath.length()) {
                    filename = imagePath.substr(lastSlash + 1);
                }
                
                bool loaded = false;
                
                // Try 1: Relative path (primary - most reliable)
                // This matches the pattern used in loadAssets() function
                std::string absPath = "assets/sprites/" + filename;
                loaded = schools[currentSchoolIndex].texture->loadFromFile(absPath);
                if (loaded) {
                    imagePath = absPath;
                }
                
                // Try 2: Relative path with backslashes (Windows format)
                if (!loaded) {
                    std::string absPath2 = "assets\\sprites\\" + filename;
                    loaded = schools[currentSchoolIndex].texture->loadFromFile(absPath2);
                    if (loaded) {
                        imagePath = absPath2;
                    }
                }
                
                // Try 3: Original path as-is (might be relative or absolute)
                if (!loaded) {
                    loaded = schools[currentSchoolIndex].texture->loadFromFile(imagePath);
                }
                
                // Try 4: Convert backslashes to forward slashes
                if (!loaded) {
                    std::string altPath = imagePath;
                    for (size_t j = 0; j < altPath.length(); j++) {
                        if (altPath[j] == '\\') altPath[j] = '/';
                    }
                    loaded = schools[currentSchoolIndex].texture->loadFromFile(altPath);
                    if (loaded) {
                        imagePath = altPath;
                    }
                }
                
                // Try 5: Relative path from project root
                if (!loaded) {
                    std::string relativePath = "assets/sprites/" + filename;
                    loaded = schools[currentSchoolIndex].texture->loadFromFile(relativePath);
                    if (loaded) {
                        imagePath = relativePath;
                    }
                }
                
                // Try 6: Absolute path for buildings folder (for default school.png)
                if (!loaded && filename.find("school.png") != std::string::npos) {
                    std::string absPathBuildings = "assets/buildings/school.png";
                    loaded = schools[currentSchoolIndex].texture->loadFromFile(absPathBuildings);
                    if (loaded) {
                        imagePath = absPathBuildings;
                    }
                }
                
                // Try 7: Relative path with buildings folder (for default school.png)
                if (!loaded && filename.find("school.png") != std::string::npos) {
                    std::string relativePath = "assets/buildings/school.png";
                    loaded = schools[currentSchoolIndex].texture->loadFromFile(relativePath);
                    if (loaded) {
                        imagePath = relativePath;
                    }
                }
                
                if (loaded) {
                    // Verify texture has valid size
                    sf::Vector2u texSize = schools[currentSchoolIndex].texture->getSize();
                    if (texSize.x > 0 && texSize.y > 0) {
                        schools[currentSchoolIndex].sprite = new sf::Sprite(*schools[currentSchoolIndex].texture);
                        float maxDim = std::max(static_cast<float>(texSize.x), static_cast<float>(texSize.y));
                        if (maxDim > 0.f) {
                            float scale = logoSize / maxDim;
                            schools[currentSchoolIndex].sprite->setScale(scale, scale);
                        }
                        // Initialize sprite with white color (full opacity)
                        schools[currentSchoolIndex].sprite->setColor(sf::Color::White);
                        schools[currentSchoolIndex].valid = true;
                    } else {
                        // Texture loaded but has invalid size
                        delete schools[currentSchoolIndex].texture;
                        schools[currentSchoolIndex].texture = nullptr;
                        schools[currentSchoolIndex].valid = false;
                    }
                } else {
                    delete schools[currentSchoolIndex].texture;
                    schools[currentSchoolIndex].texture = nullptr;
                    schools[currentSchoolIndex].valid = false;
                }
            } else if (currentSchoolIndex >= 0 && currentSchoolIndex < maxSchools && schools) {
                // Parse detail lines (Sector, Rating, Subjects)
                std::string line = overlayContent.lines[i];
                // Remove leading spaces
                while (line.length() > 0 && line[0] == ' ') {
                    line = line.substr(1);
                }
                
                if (line.find("Sector:") == 0) {
                    size_t colonPos = line.find(": ");
                    if (colonPos != std::string::npos && colonPos + 2 < line.length()) {
                        schools[currentSchoolIndex].sector = line.substr(colonPos + 2);
                    }
                } else if (line.find("Rating:") == 0) {
                    size_t colonPos = line.find(": ");
                    if (colonPos != std::string::npos && colonPos + 2 < line.length()) {
                        schools[currentSchoolIndex].rating = line.substr(colonPos + 2);
                    }
                } else if (line.find("Subjects:") == 0) {
                    size_t colonPos = line.find(": ");
                    if (colonPos != std::string::npos && colonPos + 2 < line.length()) {
                        schools[currentSchoolIndex].subjects = line.substr(colonPos + 2);
                    }
                }
            }
        }
        
        schoolCount = currentSchoolIndex + 1;
        
        // Second pass: Render horizontal flex row cards
        float currentY = startY;
        
        // Draw header if present (pixel font, dark brown)
        if (overlayContent.linesCount > 0 && overlayContent.lines[0].find("===") != std::string::npos) {
            sf::Text headerText;
            headerText.setFont(uiFont);
            headerText.setCharacterSize(24);
            headerText.setStyle(sf::Text::Bold);
            headerText.setFillColor(sf::Color(80, 50, 20, static_cast<sf::Uint8>(255 * overlayAlpha))); // Dark brown
            headerText.setString(overlayContent.lines[0]);
            sf::FloatRect headerBounds = headerText.getLocalBounds();
            float headerY = currentY + (lineHeight - headerBounds.height) / 2.f - headerBounds.top;
            headerText.setPosition(contentX, headerY);
            window->draw(headerText);
            currentY += lineHeight + 10.f; // Extra spacing after header
        }
        
        // Draw each school as a horizontal flex row card
        for (int i = 0; i < schoolCount; i++) {
            float cardY = currentY;
            
            // LEFT COLUMN: Image container (fixed width)
            float imageX = contentX;
            float imageY = cardY + cardPadding;
            
            // Draw image background/container (parchment theme)
            sf::RectangleShape imageContainer(sf::Vector2f(logoSize, logoSize));
            imageContainer.setPosition(imageX, imageY);
            imageContainer.setFillColor(sf::Color(232, 212, 165, static_cast<sf::Uint8>(255 * overlayAlpha))); // Parchment
            sf::Color brownBorder(139, 90, 43, static_cast<sf::Uint8>(255 * overlayAlpha));
            imageContainer.setOutlineColor(brownBorder);
            imageContainer.setOutlineThickness(4.f); // Pixel-art border
            window->draw(imageContainer);
            
            // Draw school logo (centered in container)
            if (schools[i].valid && schools[i].sprite && schools[i].texture) {
                // Get the actual texture size
                sf::Vector2u texSize = schools[i].texture->getSize();
                sf::Vector2f spriteScale = schools[i].sprite->getScale();
                float spriteWidth = static_cast<float>(texSize.x) * spriteScale.x;
                float spriteHeight = static_cast<float>(texSize.y) * spriteScale.y;
                
                // Center the sprite in the container
                float spriteX = imageX + (logoSize - spriteWidth) / 2.f;
                float spriteY = imageY + (logoSize - spriteHeight) / 2.f;
                
                // Set sprite origin to top-left for accurate positioning
                schools[i].sprite->setOrigin(0.f, 0.f);
                schools[i].sprite->setPosition(spriteX, spriteY);
                
                // Apply overlay alpha to sprite for fade effects (ensure white base color)
                sf::Color spriteColor(255, 255, 255, static_cast<sf::Uint8>(255 * overlayAlpha));
                schools[i].sprite->setColor(spriteColor);
                
                window->draw(*schools[i].sprite);
            } else {
                // Placeholder text if no image (pixel font, brown)
                sf::Text placeholder;
                placeholder.setFont(uiFont);
                placeholder.setCharacterSize(20); // Increased from 12 to 20 for consistency
                placeholder.setFillColor(sf::Color(139, 90, 43, static_cast<sf::Uint8>(255 * overlayAlpha))); // Brown
                placeholder.setString("No\nImage");
                sf::FloatRect placeholderBounds = placeholder.getLocalBounds();
                float placeholderX = imageX + (logoSize - placeholderBounds.width) / 2.f - placeholderBounds.left;
                float placeholderY = imageY + (logoSize - placeholderBounds.height) / 2.f - placeholderBounds.top;
                placeholder.setPosition(placeholderX, placeholderY);
                window->draw(placeholder);
            }
            
            // RIGHT COLUMN: Text information (vertical flex column)
            float textX = imageX + logoSize + cardGap;
            float textY = cardY + cardPadding;
            float textLineSpacing = 35.f * overlayContentZoom; // Apply zoom to spacing
            float availableTextWidth = panelWidth - (textX - panelX) - 40.f; // Available width for text
            
            // Helper function to wrap text
            std::string (*wrapText)(const std::string&, unsigned int, const sf::Font&, float) = [](const std::string& text, unsigned int fontSize, const sf::Font& uiFont, float availableTextWidth) -> std::string {
                sf::Text testText;
                testText.setFont(uiFont);
                testText.setCharacterSize(fontSize);
                testText.setString(text);
                sf::FloatRect bounds = testText.getLocalBounds();
                
                if (bounds.width <= availableTextWidth) {
                    return text;
                }
                
                std::string result = "";
                std::string currentLine = "";
                std::istringstream iss(text);
                std::string word;
                
                while (iss >> word) {
                    std::string testLine = currentLine.empty() ? word : currentLine + " " + word;
                    testText.setString(testLine);
                    sf::FloatRect testBounds = testText.getLocalBounds();
                    
                    if (testBounds.width > availableTextWidth && !currentLine.empty()) {
                        result += currentLine + "\n";
                        currentLine = word;
                    } else {
                        currentLine = testLine;
                    }
                }
                if (!currentLine.empty()) {
                    result += currentLine;
                }
                return result;
            };
            
            // Row 1: School Name (Bold/Header) - pixel font, dark brown
            sf::Text nameText;
            nameText.setFont(uiFont);
            nameText.setCharacterSize(static_cast<unsigned int>(40 * overlayContentZoom)); // Apply zoom
            nameText.setStyle(sf::Text::Bold);
            nameText.setFillColor(sf::Color(80, 50, 20, static_cast<sf::Uint8>(255 * overlayAlpha))); // Dark brown
            nameText.setString(wrapText(schools[i].name, 40, uiFont, availableTextWidth));
            nameText.setPosition(textX, textY);
            window->draw(nameText);
            textY += textLineSpacing + 4.f;
            
            // Row 2: Sector
            sf::Text sectorText;
            sectorText.setFont(uiFont);
            sectorText.setCharacterSize(static_cast<unsigned int>(32 * overlayContentZoom)); // Apply zoom
            sectorText.setFillColor(sf::Color(200, 210, 230, static_cast<sf::Uint8>(255 * overlayAlpha)));
            sectorText.setString(wrapText("SECTOR: " + schools[i].sector, 32, uiFont, availableTextWidth));
            sectorText.setPosition(textX, textY);
            window->draw(sectorText);
            textY += textLineSpacing;
            
            // Row 3: Rating
            sf::Text ratingText;
            ratingText.setFont(uiFont);
            ratingText.setCharacterSize(static_cast<unsigned int>(32 * overlayContentZoom)); // Apply zoom
            ratingText.setFillColor(sf::Color(200, 210, 230, static_cast<sf::Uint8>(255 * overlayAlpha)));
            ratingText.setString(wrapText("RATING: " + schools[i].rating, 32, uiFont, availableTextWidth));
            ratingText.setPosition(textX, textY);
            window->draw(ratingText);
            textY += textLineSpacing;
            
            // Row 4: Subjects
            sf::Text subjectsText;
            subjectsText.setFont(uiFont);
            subjectsText.setCharacterSize(static_cast<unsigned int>(32 * overlayContentZoom)); // Apply zoom
            subjectsText.setFillColor(sf::Color(200, 210, 230, static_cast<sf::Uint8>(255 * overlayAlpha)));
            subjectsText.setString(wrapText("SUBJECTS: " + schools[i].subjects, 32, uiFont, availableTextWidth));
            subjectsText.setPosition(textX, textY);
            window->draw(subjectsText);
            
            // Move to next card
            currentY += logoSize + cardPadding * 2 + cardSpacing;
        }
        
        // Clean up
        if (schools) {
            for (int i = 0; i < maxSchools; i++) {
                if (schools[i].sprite) {
                    delete schools[i].sprite;
                }
                if (schools[i].texture) {
                    delete schools[i].texture;
                }
            }
            delete[] schools;
        }
    }
    
    // Draw medicine with image display
    void drawMedicineImageDisplay(float panelX, float panelY, float panelWidth, float panelHeight,
                                  float contentX, float startY, float lineHeight) {
        float imageSize = 150.f;
        float imageX = contentX;
        float imageY = startY + 20.f;  // Align with first text line
        
        // Draw medicine image on the left side
        bool imageLoaded = false;
        if (overlayContent.imageCount > 0 && overlayContent.imagePaths && 
            overlayContent.imagePaths[0].length() > 0) {
            sf::Texture medicineTexture;
            if (medicineTexture.loadFromFile(overlayContent.imagePaths[0])) {
                imageLoaded = true;
                
                sf::Sprite medicineSprite(medicineTexture);
                float scale = imageSize / std::max(medicineTexture.getSize().x, medicineTexture.getSize().y);
                medicineSprite.setScale(scale, scale);
                medicineSprite.setPosition(imageX, imageY);
                
                // Draw image background (parchment theme)
                sf::RectangleShape imageBg(sf::Vector2f(imageSize + 20.f, imageSize + 20.f));
                imageBg.setPosition(imageX - 10.f, imageY - 10.f);
                imageBg.setFillColor(sf::Color(232, 212, 165, 255)); // Parchment
                sf::Color brownBorder(139, 90, 43, 255);
                imageBg.setOutlineColor(brownBorder);
                imageBg.setOutlineThickness(4.f); // Pixel-art border
                window->draw(imageBg);
                window->draw(medicineSprite);
            }
        }
        
        // Draw text information on the right side of the image
        float textX = imageLoaded ? (imageX + imageSize + 30.f) : contentX; // Start after image if loaded
        float currentY = startY;
        
        for (int i = 0; i < overlayContent.linesCount; ++i) {
            float y = currentY;
            
            sf::Text lineText;
            lineText.setFont(uiFont);
            lineText.setCharacterSize(static_cast<unsigned int>(38 * overlayContentZoom)); // Apply zoom
            lineText.setFillColor(sf::Color(60, 40, 20, 255)); // Dark brown pixel text
            
            // Get available width for text (account for image if present)
            float availableWidth = panelWidth - (textX - panelX) - 40.f; // Right padding
            
            // Wrap text if it exceeds available width
            std::string originalText = overlayContent.lines[i];
            std::string displayText = originalText;
            lineText.setString(displayText);
            sf::FloatRect textBounds = lineText.getLocalBounds();
            
            // If text is too wide, wrap it
            if (textBounds.width > availableWidth && originalText.length() > 0) {
                displayText = "";
                std::string currentLine = "";
                std::istringstream iss(originalText);
                std::string word;
                
                while (iss >> word) {
                    std::string testLine = currentLine.empty() ? word : currentLine + " " + word;
                    lineText.setString(testLine);
                    sf::FloatRect testBounds = lineText.getLocalBounds();
                    
                    if (testBounds.width > availableWidth && !currentLine.empty()) {
                        displayText += currentLine + "\n";
                        currentLine = word;
                    } else {
                        currentLine = testLine;
                    }
                }
                if (!currentLine.empty()) {
                    displayText += currentLine;
                }
            }
            
            lineText.setString(displayText);
            sf::FloatRect lineBounds = lineText.getLocalBounds();
            float lineTextY = y + (lineHeight - lineBounds.height) / 2.f - lineBounds.top;
            lineText.setPosition(textX, lineTextY);
            window->draw(lineText);
            
            currentY += lineHeight;
        }
    }

    void drawOverlayPanel() {
        if (overlayState == OVERLAY_NONE || overlayAlpha <= 0.0f) return;
        if (!fontLoaded) return;

        sf::Vector2u winSize = window->getSize();
        float w = static_cast<float>(winSize.x);
        float h = static_cast<float>(winSize.y);

        // (A) DARKENED BACKGROUND OVERLAY - Fullscreen semi-transparent black
        sf::RectangleShape darkOverlay(sf::Vector2f(w, h));
        darkOverlay.setPosition(0.f, 0.f);
        darkOverlay.setFillColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(120 * overlayAlpha)));
        window->draw(darkOverlay);

        // Fixed panel size with scrolling
        float basePanelWidth = w * 0.6f;
        float basePanelHeight = h * 0.6f;
        float lineHeight = 70.f * overlayContentZoom; // Apply zoom to line height (increased for better spacing)
        float headerHeight = 50.f;
        float padding = 40.f;
        
        // Calculate actual content height needed
        float contentHeight = headerHeight + padding;
        if (overlayContent.displayType == 1) {
            // ID Card - fixed height (increased to accommodate larger text)
            contentHeight += 500.f; // Increased from 400.f to 500.f
        } else if (overlayContent.displayType == 2) {
            // School logos - calculate based on school count
            int schoolCount = 0;
            for (int i = 0; i < overlayContent.linesCount; ++i) {
                if (overlayContent.lines[i].length() > 2 && 
                    overlayContent.lines[i][0] >= '1' && overlayContent.lines[i][0] <= '9' &&
                    overlayContent.lines[i][1] == '.' && overlayContent.lines[i][2] == ' ') {
                    schoolCount++;
                }
            }
            contentHeight += schoolCount * 120.f + 40.f; // 120px per school card
        } else if (overlayContent.displayType == 3) {
            // Medicine with image
            contentHeight += std::max(200.f, static_cast<float>(overlayContent.linesCount) * lineHeight);
        } else {
            // Normal text - expand based on line count with variable spacing
            // Account for extra spacing on empty lines (separators)
            float estimatedHeight = 0.f;
            for (int i = 0; i < overlayContent.linesCount; ++i) {
                std::string line = overlayContent.lines[i];
                bool isEmpty = line.empty() || (line.find_first_not_of(" \t") == std::string::npos);
                float spacingMultiplier = isEmpty ? 1.4f : 1.0f; // 40% extra for empty lines
                estimatedHeight += lineHeight * spacingMultiplier;
            }
            contentHeight += estimatedHeight + padding;
        }
        
        // Use fixed panel height (enable scrolling if content exceeds)
        float panelHeight = basePanelHeight;
        float panelWidth = basePanelWidth;
        float centerX = w * 0.5f;
        float centerY = h * 0.5f;
        
        // Apply scale animation
        float scaledWidth = panelWidth * overlayScale;
        float scaledHeight = panelHeight * overlayScale;
        float panelX = centerX - scaledWidth * 0.5f;
        float panelY = centerY - scaledHeight * 0.5f;

        // (B) CENTER PANEL - Parchment-colored with brown pixel-art frame
        // Parchment colors: #e8d4a5 (232, 212, 165) to #f2e3b6 (242, 227, 182)
        sf::Uint8 alpha = static_cast<sf::Uint8>(255 * overlayAlpha);
        sf::Color parchmentColor(232, 212, 165, alpha); // Warm parchment base
        sf::Color brownBorder(139, 90, 43, alpha); // Pixel-art brown frame
        
        // Main window panel - Parchment fill
        sf::RectangleShape panel(sf::Vector2f(scaledWidth, scaledHeight));
        panel.setPosition(panelX, panelY);
        panel.setFillColor(parchmentColor);
        panel.setOutlineColor(brownBorder);
        panel.setOutlineThickness(9.f); // 8-10px thick pixel-art border
        window->draw(panel);

        // (C) TITLE BAR - Centered at top with pixel font
        float titleHeaderHeight = 50.f * overlayScale;
        sf::RectangleShape titleBar(sf::Vector2f(scaledWidth, titleHeaderHeight));
        titleBar.setPosition(panelX, panelY);
        sf::Color titleBarColor(200, 180, 140, alpha); // Slightly darker parchment for title bar
        titleBar.setFillColor(titleBarColor);
        titleBar.setOutlineColor(brownBorder);
        titleBar.setOutlineThickness(9.f);
        window->draw(titleBar);

        // Title text - centered, pixel font, bold/larger
        sf::Text title;
        title.setFont(uiFont);
        title.setCharacterSize(static_cast<unsigned int>(24 * overlayScale * overlayContentZoom)); // Apply zoom
        title.setStyle(sf::Text::Bold);
        title.setFillColor(sf::Color(80, 50, 20, alpha)); // Dark brown text for readability
        title.setString(overlayContent.title);
        sf::FloatRect titleBounds = title.getLocalBounds();
        float titleX = panelX + (scaledWidth - titleBounds.width) / 2.f - titleBounds.left;
        float titleY = panelY + (titleHeaderHeight - titleBounds.height) / 2.f - titleBounds.top;
        title.setPosition(titleX, titleY);
        window->draw(title);

        // Close button (top-right, brown pixel-art style)
        float closeW = 80.f * overlayScale;
        float closeH = 30.f * overlayScale;
        float closeX = panelX + scaledWidth - closeW - 15.f * overlayScale;
        float closeY = panelY + 10.f * overlayScale;
        sf::RectangleShape closeBtn(sf::Vector2f(closeW, closeH));
        closeBtn.setPosition(closeX, closeY);
        sf::Color closeBtnColor(180, 100, 60, alpha); // Brown button
        closeBtn.setFillColor(closeBtnColor);
        closeBtn.setOutlineColor(brownBorder);
        closeBtn.setOutlineThickness(3.f);
        window->draw(closeBtn);

        sf::Text closeText;
        closeText.setFont(uiFont);
        closeText.setCharacterSize(static_cast<unsigned int>(20 * overlayScale));
        closeText.setFillColor(sf::Color(255, 240, 220, alpha)); // Light parchment text
        closeText.setString("Close");
        sf::FloatRect closeTextBounds = closeText.getLocalBounds();
        float closeTextX = closeX + (closeW - closeTextBounds.width) / 2.f - closeTextBounds.left;
        float closeTextY = closeY + (closeH - closeTextBounds.height) / 2.f - closeTextBounds.top;
        closeText.setPosition(closeTextX, closeTextY);
        window->draw(closeText);

        overlayCloseBounds = sf::FloatRect(closeX, closeY, closeW, closeH);

        // Zoom buttons (next to close button)
        float zoomBtnW = 60.f * overlayScale;
        float zoomBtnH = 30.f * overlayScale;
        float zoomInX = closeX - zoomBtnW - 10.f * overlayScale;
        float zoomOutX = zoomInX - zoomBtnW - 5.f * overlayScale;
        float zoomBtnY = closeY;
        
        // Zoom In button
        sf::RectangleShape zoomInBtn(sf::Vector2f(zoomBtnW, zoomBtnH));
        zoomInBtn.setPosition(zoomInX, zoomBtnY);
        zoomInBtn.setFillColor(sf::Color(180, 100, 60, alpha));
        zoomInBtn.setOutlineColor(brownBorder);
        zoomInBtn.setOutlineThickness(3.f);
        window->draw(zoomInBtn);
        
        sf::Text zoomInText;
        zoomInText.setFont(uiFont);
        zoomInText.setCharacterSize(static_cast<unsigned int>(18 * overlayScale));
        zoomInText.setFillColor(sf::Color(255, 240, 220, alpha));
        zoomInText.setString("+");
        sf::FloatRect zoomInTextBounds = zoomInText.getLocalBounds();
        float zoomInTextX = zoomInX + (zoomBtnW - zoomInTextBounds.width) / 2.f - zoomInTextBounds.left;
        float zoomInTextY = zoomBtnY + (zoomBtnH - zoomInTextBounds.height) / 2.f - zoomInTextBounds.top;
        zoomInText.setPosition(zoomInTextX, zoomInTextY);
        window->draw(zoomInText);
        
        overlayZoomInBounds = sf::FloatRect(zoomInX, zoomBtnY, zoomBtnW, zoomBtnH);
        
        // Zoom Out button
        sf::RectangleShape zoomOutBtn(sf::Vector2f(zoomBtnW, zoomBtnH));
        zoomOutBtn.setPosition(zoomOutX, zoomBtnY);
        zoomOutBtn.setFillColor(sf::Color(180, 100, 60, alpha));
        zoomOutBtn.setOutlineColor(brownBorder);
        zoomOutBtn.setOutlineThickness(3.f);
        window->draw(zoomOutBtn);
        
        sf::Text zoomOutText;
        zoomOutText.setFont(uiFont);
        zoomOutText.setCharacterSize(static_cast<unsigned int>(18 * overlayScale));
        zoomOutText.setFillColor(sf::Color(255, 240, 220, alpha));
        zoomOutText.setString("-");
        sf::FloatRect zoomOutTextBounds = zoomOutText.getLocalBounds();
        float zoomOutTextX = zoomOutX + (zoomBtnW - zoomOutTextBounds.width) / 2.f - zoomOutTextBounds.left;
        float zoomOutTextY = zoomBtnY + (zoomBtnH - zoomOutTextBounds.height) / 2.f - zoomOutTextBounds.top;
        zoomOutText.setPosition(zoomOutTextX, zoomOutTextY);
        window->draw(zoomOutText);
        
        overlayZoomOutBounds = sf::FloatRect(zoomOutX, zoomBtnY, zoomBtnW, zoomBtnH);

        // Content area with scrolling
        float contentX = panelX + 20.f * overlayScale;
        float contentY = panelY + titleHeaderHeight + 20.f * overlayScale;
        float visibleContentHeight = scaledHeight - titleHeaderHeight - 40.f * overlayScale;
        
        // Calculate max scroll
        float totalContentHeight = contentHeight - headerHeight;
        overlayMaxScroll = std::max(0.f, totalContentHeight - visibleContentHeight);
        
        // Clamp scroll offset
        if (overlayScrollOffset < 0.f) overlayScrollOffset = 0.f;
        if (overlayScrollOffset > overlayMaxScroll) overlayScrollOffset = overlayMaxScroll;
        
        float startY = contentY - overlayScrollOffset;
        
        // Apply alpha to all content
        sf::Uint8 contentAlpha = static_cast<sf::Uint8>(255 * overlayAlpha);
        
        // Set up clipping using a viewport (simpler than coordinate transformation)
        sf::View originalView = window->getView();
        sf::View contentView = originalView;
        // Set viewport to clip content area
        float viewportLeft = panelX / w;
        float viewportTop = (panelY + titleHeaderHeight) / h;
        float viewportWidth = scaledWidth / w;
        float viewportHeight = visibleContentHeight / h;
        contentView.setViewport(sf::FloatRect(viewportLeft, viewportTop, viewportWidth, viewportHeight));
        window->setView(contentView);
        
        // Handle different display types
        if (overlayContent.displayType == 1) {
            // ID Card style display
            drawIDCardDisplay(panelX, panelY, panelWidth, panelHeight, contentX, startY);
        } else if (overlayContent.displayType == 2) {
            // School logos display
            drawSchoolLogosDisplay(contentX, startY, lineHeight, scaledWidth, panelX);
        } else if (overlayContent.displayType == 3) {
            // Medicine with image display
            drawMedicineImageDisplay(panelX, panelY, panelWidth, panelHeight, contentX, startY, lineHeight);
        } else {
            // Normal text display with clipping
            float currentY = startY;
            for (int i = 0; i < overlayContent.linesCount; ++i) {
                // Check if line is empty (used as separator) for extra spacing
                std::string originalText = overlayContent.lines[i];
                bool isEmpty = originalText.empty() || (originalText.find_first_not_of(" \t") == std::string::npos);
                
                // Use extra spacing for empty lines (separators) - 40% extra spacing for visual separation
                float spacingMultiplier = isEmpty ? 1.4f : 1.0f;
                float currentLineHeight = lineHeight * spacingMultiplier;
                
                float y = currentY;
                
                // Skip drawing if outside visible area
                if (y + currentLineHeight < contentY || y > contentY + visibleContentHeight) {
                    currentY += currentLineHeight;
                    continue;
                }

                sf::Text lineText;
                lineText.setFont(uiFont);
                unsigned int fontSize = static_cast<unsigned int>(38 * overlayScale * overlayContentZoom); // Apply zoom
                lineText.setCharacterSize(fontSize);
                lineText.setFillColor(sf::Color(60, 40, 20, contentAlpha)); // Dark brown text
                
                // Get available width for text (account for padding and scrollbar)
                float availableWidth = scaledWidth - 40.f * overlayScale - 20.f * overlayScale; // Left padding + right margin
                
                // Wrap text if it exceeds available width
                std::string displayText = originalText;
                lineText.setString(displayText);
                sf::FloatRect textBounds = lineText.getLocalBounds();
                
                // If text is too wide, wrap it
                if (textBounds.width > availableWidth && originalText.length() > 0) {
                    displayText = "";
                    std::string currentLine = "";
                    std::istringstream iss(originalText);
                    std::string word;
                    
                    while (iss >> word) {
                        std::string testLine = currentLine.empty() ? word : currentLine + " " + word;
                        lineText.setString(testLine);
                        sf::FloatRect testBounds = lineText.getLocalBounds();
                        
                        if (testBounds.width > availableWidth && !currentLine.empty()) {
                            displayText += currentLine + "\n";
                            currentLine = word;
                        } else {
                            currentLine = testLine;
                        }
                    }
                    if (!currentLine.empty()) {
                        displayText += currentLine;
                    }
                }
                
                lineText.setString(displayText);
                // Center text vertically within line
                sf::FloatRect lineBounds = lineText.getLocalBounds();
                float lineTextY = y + (currentLineHeight - lineBounds.height) / 2.f - lineBounds.top;
                lineText.setPosition(contentX, lineTextY);
                window->draw(lineText);
                
                // Update current Y position with appropriate spacing
                currentY += currentLineHeight;
            }
        }
        
        // Restore original view
        window->setView(originalView);
        
        // Draw scrollbar if content exceeds visible area
        if (overlayMaxScroll > 0.f) {
            float scrollBarWidth = 6.f * overlayScale;
            float scrollBarX = panelX + scaledWidth - scrollBarWidth - 10.f * overlayScale;
            float scrollBarHeight = visibleContentHeight;
            float scrollThumbHeight = std::max(20.f * overlayScale, (visibleContentHeight / totalContentHeight) * scrollBarHeight);
            float scrollThumbY = contentY + (overlayMaxScroll > 0 ? (overlayScrollOffset / overlayMaxScroll) * (scrollBarHeight - scrollThumbHeight) : 0.f);
            
            // Scroll bar background
            sf::RectangleShape scrollBarBg(sf::Vector2f(scrollBarWidth, scrollBarHeight));
            scrollBarBg.setPosition(scrollBarX, contentY);
            scrollBarBg.setFillColor(sf::Color(139, 90, 43, static_cast<sf::Uint8>(150 * overlayAlpha))); // Brown
            window->draw(scrollBarBg);
            
            // Scroll thumb
            sf::RectangleShape scrollThumb(sf::Vector2f(scrollBarWidth, scrollThumbHeight));
            scrollThumb.setPosition(scrollBarX, scrollThumbY);
            scrollThumb.setFillColor(sf::Color(139, 90, 43, static_cast<sf::Uint8>(220 * overlayAlpha))); // Darker brown
            window->draw(scrollThumb);
        }
    }

    // Hover tooltip for nodes (shows stop name when cursor is over a stop sprite)
    void drawNodeTooltip() {
        if (!fontLoaded || !transportGraph || !nodeCoords) return;

        // Mouse position in world (map) coordinates and screen coordinates
        sf::Vector2i mousePixel = sf::Mouse::getPosition(*window);
        sf::Vector2f mouseWorld = window->mapPixelToCoords(mousePixel, mapView);
        sf::Vector2f mouseScreen = window->mapPixelToCoords(mousePixel, window->getDefaultView());

        int n = transportGraph->getNumVertices();
        int hoveredIndex = -1;

        // Check for sprite hover by checking sprite bounds
        for (int i = 0; i < n; i++) {
            if (i >= nodeCoordCount || !nodeCoords[i].hasCoord) continue;
            if (!isValidCoord(nodeCoords[i].x) || !isValidCoord(nodeCoords[i].y)) continue;
            
            float x = nodeCoords[i].x;
            float y = nodeCoords[i].y;
            string name = Utils::toUpper(transportGraph->getVertexName(i));
            
            // Get sprite position (with offsets applied)
            float spriteX = x;
            float spriteY = y;
            sf::Texture* spriteTex = nullptr;
            bool hasSprite = false;
            
            // Determine which sprite to check based on stop name and get its position
            if (name.find("PIMS") != string::npos && spritePIMSHospitalLoaded) {
                spriteX = x + 200.f;
                spriteY = y;
                spriteTex = &spritePIMSHospital;
                hasSprite = true;
            } else if (name.find("BEACONHOUSE") != string::npos && spriteBeaconhouseLoaded) {
                spriteX = x;
                spriteY = y;
                spriteTex = &spriteBeaconhouse;
                hasSprite = true;
            } else if ((name.find("CENTURUS") != string::npos || name.find("CENTAURUS") != string::npos) && spriteCentaurusLoaded) {
                spriteX = x + 200.f;
                spriteY = y - 200.f;
                spriteTex = &spriteCentaurus;
                hasSprite = true;
            } else if (name.find("F-6") != string::npos && name.find("SUPER") != string::npos && spriteF6SuperMarketLoaded) {
                spriteX = x;
                spriteY = y + 300.f;
                spriteTex = &spriteF6SuperMarket;
                hasSprite = true;
            } else if (name.find("F-10") != string::npos && spriteF10ParkLoaded) {
                spriteX = x;
                spriteY = y - 100.f;
                spriteTex = &spriteF10Park;
                hasSprite = true;
            } else if (name.find("F-7") != string::npos && name.find("JINNAH") != string::npos && spriteF7JinnahLoaded) {
                spriteX = x - 300.f;
                spriteY = y;
                spriteTex = &spriteF7Jinnah;
                hasSprite = true;
            } else if ((name.find("F-8") != string::npos || name.find("KECHARI") != string::npos || name.find("KACHERI") != string::npos) && spriteF8KechariLoaded) {
                spriteX = x - 300.f;
                spriteY = y;
                spriteTex = &spriteF8Kechari;
                hasSprite = true;
            } else if (name.find("LAKE VIEW") != string::npos && spriteLakeViewParkLoaded) {
                spriteX = x + 300.f;
                spriteY = y;
                spriteTex = &spriteLakeViewPark;
                hasSprite = true;
            } else if (name.find("FAISAL") != string::npos && spriteFaisalMosqueLoaded) {
                spriteX = x;
                spriteY = y + 300.f;
                spriteTex = &spriteFaisalMosque;
                hasSprite = true;
            } else if (name.find("G-10") != string::npos && name.find("MARKAZ") != string::npos && spriteG10MarkazLoaded) {
                spriteX = x;
                spriteY = y - 100.f;
                spriteTex = &spriteG10Markaz;
                hasSprite = true;
            } else if (name.find("G-9") != string::npos && (name.find("ADDA") != string::npos || name.find("BUS") != string::npos) && spriteG9AddaLoaded) {
                spriteX = x;
                spriteY = y - 100.f;
                spriteTex = &spriteG9Adda;
                hasSprite = true;
            } else if (name.find("BLUE AREA") != string::npos && spriteBlueAreaLoaded) {
                spriteX = x + 200.f;
                spriteY = y + 400.f;
                spriteTex = &spriteBlueArea;
                hasSprite = true;
            }
            
            // Check if mouse is over the sprite
            if (hasSprite && spriteTex) {
                sf::Sprite testSprite(*spriteTex);
                testSprite.setPosition(spriteX, spriteY);
                sf::FloatRect bounds = testSprite.getLocalBounds();
                testSprite.setOrigin(bounds.width / 2.f, bounds.height);
                
                // Get global bounds (world coordinates)
                sf::FloatRect globalBounds = testSprite.getGlobalBounds();
                
                // Check if mouse is within sprite bounds
                if (globalBounds.contains(mouseWorld)) {
                    hoveredIndex = i;
                    break;
                }
            } else {
                // Fallback: check distance from node coordinates for stops without sprites
                float dx = mouseWorld.x - x;
                float dy = mouseWorld.y - y;
                float distSq = dx * dx + dy * dy;
                float hoverRadiusSq = 400.f; // 20 pixel radius
                if (distSq <= hoverRadiusSq) {
                    hoveredIndex = i;
                    break;
                }
            }
        }

        // Check for bus hover if there are tracked buses
        bool busHovered = false;
        string busTooltipText = "";
        if (trackedBusesCount > 0) {
            for (int i = 0; i < trackedBusesCount; i++) {
                BusVisual& busVisual = trackedBuses[i];
                if (busVisual.bus && busVisual.routeVerticesCount > 0) {
                    int fromIndex = busVisual.routeVertices[busVisual.currentSegment];
                    int toIndex = busVisual.routeVertices[busVisual.currentSegment + 1];
                    if (fromIndex >= 0 && fromIndex < nodeCoordCount &&
                        toIndex >= 0 && toIndex < nodeCoordCount) {
                        sf::Vector2f a(nodeCoords[fromIndex].x, nodeCoords[fromIndex].y);
                        sf::Vector2f b(nodeCoords[toIndex].x, nodeCoords[toIndex].y);
                        sf::Vector2f busPos = a + (b - a) * busVisual.t;
                        
                        float dx = mouseWorld.x - busPos.x;
                        float dy = mouseWorld.y - busPos.y;
                        float distSq = dx * dx + dy * dy;
                        if (distSq <= 400.f) { // 20 pixel radius
                            busHovered = true;
                            if (busVisual.bus->busNo.length() > 0) {
                                busTooltipText = "Bus No: " + busVisual.bus->busNo;
                            } else {
                                busTooltipText = "Bus: In Transit";
                            }
                            break; // Only show tooltip for first hovered bus
                        }
                    }
                }
            }
        }

        // Draw tooltip next to cursor
        if (hoveredIndex != -1) {
            const string name = transportGraph->getVertexName(hoveredIndex);
            string tooltipText = "Stop: " + name;
            
            // Build tooltip content
            string fullText = tooltipText;
            
            // Add passenger count if available (placeholder for future enhancement)
            // fullText += "\nPassengers: 0";
            
            drawTooltipBox(mouseScreen.x + 15.f, mouseScreen.y - 10.f, fullText);
        } else if (busHovered) {
            drawTooltipBox(mouseScreen.x + 15.f, mouseScreen.y - 10.f, busTooltipText);
        }
    }

    // Helper function to draw a tooltip box
    void drawTooltipBox(float x, float y, const string& text) {
        if (!fontLoaded) return;
        
        // Convert to lines if needed
        string* lines = new string[1];
        lines[0] = text;
        int lineCount = 1;
        
        // Check if text contains newlines
        size_t newlinePos = text.find('\n');
        if (newlinePos != string::npos) {
            // Split into multiple lines
            lineCount = 2;
            lines = new string[2];
            lines[0] = text.substr(0, newlinePos);
            lines[1] = text.substr(newlinePos + 1);
        }
        
        // Calculate text bounds
        float maxWidth = 0.f;
        float totalHeight = 0.f;
        float lineHeight = 32.f;
        
        sf::Text measureText;
        measureText.setFont(uiFont);
        measureText.setCharacterSize(24);
        
        for (int i = 0; i < lineCount; i++) {
            measureText.setString(lines[i]);
            sf::FloatRect bounds = measureText.getLocalBounds();
            if (bounds.width > maxWidth) maxWidth = bounds.width;
            totalHeight += lineHeight;
        }
        
        // Draw background with drop shadow (Floating Info Card style)
        // Drop shadow (offset)
        sf::RectangleShape shadow(sf::Vector2f(maxWidth + 16.f + 4.f, totalHeight + 12.f + 4.f));
        shadow.setPosition(x + 3.f, y + 3.f);
        shadow.setFillColor(sf::Color(0, 0, 0, 120)); // Black shadow
        shadow.setOutlineThickness(0);
        window->draw(shadow);
        
        // Main background (White)
        sf::RectangleShape bg(sf::Vector2f(maxWidth + 16.f, totalHeight + 12.f));
        bg.setPosition(x, y);
        bg.setFillColor(sf::Color(255, 255, 255, 250)); // White background
        bg.setOutlineColor(sf::Color(200, 200, 200, 255));
        bg.setOutlineThickness(1.f);
        window->draw(bg);
        
        // Draw text lines
        float currentY = y + 8.f;
        for (int i = 0; i < lineCount; i++) {
            sf::Text textObj;
            textObj.setFont(uiFont);
            textObj.setCharacterSize(24);
            textObj.setString(lines[i]);
            textObj.setFillColor(sf::Color(0, 0, 0, 255)); // Black text
            // Center text vertically within line
            sf::FloatRect textBounds = textObj.getLocalBounds();
            float textY = currentY + (lineHeight - textBounds.height) / 2.f - textBounds.top;
            textObj.setPosition(x + 8.f, textY);
            window->draw(textObj);
            currentY += lineHeight;
        }
        
        delete[] lines;
    }

    void drawSidebar(float sidebarWidth) {
        // Fixed width sidebar (320px)
        const float FIXED_SIDEBAR_WIDTH = 320.f;
        sidebarWidth = FIXED_SIDEBAR_WIDTH;
        
        sf::Vector2u winSize = window->getSize();
        float height = static_cast<float>(winSize.y);
        float xOffset = -sidebarCurrentOffset;
        const float PADDING = 20.f; // Internal padding

        // Parchment Theme: Warm parchment background with brown border
        sf::RectangleShape panel(sf::Vector2f(sidebarWidth, height));
        panel.setPosition(xOffset, 0.f);
        panel.setFillColor(sf::Color(242, 227, 182, 250)); // Warm parchment (#f2e3b6)
        panel.setOutlineThickness(0);
        window->draw(panel);
        
        // Brown border (thick pixel-art style) on right edge
        float separatorX = xOffset + sidebarWidth;
        sf::RectangleShape separator(sf::Vector2f(8.f, height));
        separator.setPosition(separatorX, 0.f);
        separator.setFillColor(sf::Color(139, 90, 43, 255)); // Brown pixel-art border
        window->draw(separator);

        if (!fontLoaded) return;

        // Title "Command Center" - properly aligned (dark brown text)
        sf::Text title;
        title.setFont(uiFont);
        title.setCharacterSize(28);
        title.setStyle(sf::Text::Bold);
        title.setFillColor(sf::Color(80, 50, 20, 255)); // Dark brown text
        title.setString("COMMAND CENTER");
        sf::FloatRect titleBounds = title.getLocalBounds();
        float titleY = 20.f - titleBounds.top;
        title.setPosition(xOffset + PADDING, titleY);
        window->draw(title);

        // Hint - properly aligned (lighter brown)
        sf::Text hint;
        hint.setFont(uiFont);
        hint.setCharacterSize(18);
        hint.setFillColor(sf::Color(120, 80, 50, 255)); // Lighter brown
        hint.setString("[Tab] toggle");
        sf::FloatRect hintBounds = hint.getLocalBounds();
        float hintX = xOffset + sidebarWidth - PADDING - hintBounds.width - hintBounds.left;
        float hintY = 22.f - hintBounds.top;
        hint.setPosition(hintX, hintY);
        window->draw(hint);

        // Mouse position for hover detection
        sf::Vector2i mousePixel = sf::Mouse::getPosition(*window);
        sf::Vector2f mouseView = window->mapPixelToCoords(mousePixel, window->getDefaultView());
        
        // Reset hover index at start of drawing
        hoveredButtonIndex = -1;

        // Draw categorized sections with headers (with scrolling)
        float startY = 60.f;
        float currentY = startY - sidebarScrollOffset;
        const float SECTION_SPACING = 10.f;
        const float BUTTON_HEIGHT = 35.f;
        const float BUTTON_SPACING = 6.f;
        const float HEADER_SPACING = 10.f;
        const float BUTTON_LEFT = xOffset + PADDING;
        const float BUTTON_WIDTH = sidebarWidth - (PADDING * 2.f);
        const float ICON_SIZE = 8.f;
        const float ICON_OFFSET = 12.f;
        
        // Calculate total content height for scrolling
        float totalContentHeight = 0.f;
        for (int s = 0; s < buttonSectionsCount; s++) {
            const ButtonSection& section = buttonSections[s];
            totalContentHeight += 24.f + HEADER_SPACING; // Header height
            totalContentHeight += section.count * (BUTTON_HEIGHT + BUTTON_SPACING);
            totalContentHeight += SECTION_SPACING;
        }
        
        // Update max scroll
        float visibleHeight = height - startY - 20.f; // Available height for buttons
        sidebarMaxScroll = std::max(0.f, totalContentHeight - visibleHeight);
        
        // Clamp scroll offset
        if (sidebarScrollOffset < 0.f) sidebarScrollOffset = 0.f;
        if (sidebarScrollOffset > sidebarMaxScroll) sidebarScrollOffset = sidebarMaxScroll;
        
        // Save original view (no clipping needed - we just offset Y positions)
        sf::View originalView = window->getView();

        for (int s = 0; s < buttonSectionsCount; s++) {
            const ButtonSection& section = buttonSections[s];
            
            // Only draw header if it's in visible area
            if (currentY + 24.f >= startY && currentY <= startY + visibleHeight) {
                // Draw section header with background bar (Parchment style)
                float headerBarHeight = 24.f;
                sf::RectangleShape headerBar(sf::Vector2f(BUTTON_WIDTH, headerBarHeight));
                headerBar.setPosition(BUTTON_LEFT, currentY);
                headerBar.setFillColor(sf::Color(200, 180, 140, 255)); // Darker parchment for header
                headerBar.setOutlineColor(sf::Color(139, 90, 43, 200)); // Brown outline
                headerBar.setOutlineThickness(2.f); // Pixel-art border
                window->draw(headerBar);
                
                // Draw header text (centered, bold) - dark brown
                sf::Text headerText;
                headerText.setFont(uiFont);
                headerText.setCharacterSize(20);
                headerText.setStyle(sf::Text::Bold);
                headerText.setFillColor(sf::Color(80, 50, 20, 255)); // Dark brown text
                headerText.setString(section.header);
                sf::FloatRect textBounds = headerText.getLocalBounds();
                float headerTextX = BUTTON_LEFT + (BUTTON_WIDTH - textBounds.width) / 2.f - textBounds.left;
                float headerTextY = currentY + (headerBarHeight - textBounds.height) / 2.f - textBounds.top;
                headerText.setPosition(headerTextX, headerTextY);
                window->draw(headerText);
            }
            
            currentY += 24.f + HEADER_SPACING; // Space after header
            
            // Draw buttons in this section
            for (int i = section.startIndex; i < section.startIndex + section.count; i++) {
                if (i >= buttonsCount) break;
                
                Button& btn = buttons[i];
                
                // Only draw buttons that are visible in the scrollable area
                if (currentY + BUTTON_HEIGHT < startY || currentY > startY + visibleHeight) {
                    currentY += BUTTON_HEIGHT + BUTTON_SPACING;
                    continue; // Skip drawing buttons outside visible area
                }
                
                // Calculate button position (accounting for scroll offset)
                sf::FloatRect rect(BUTTON_LEFT, currentY, BUTTON_WIDTH, BUTTON_HEIGHT);
                btn.bounds = rect;
                
                // Adjust hover detection for scroll
                bool hovered = rect.contains(mouseView) && 
                              currentY >= startY && currentY <= startY + visibleHeight;
                
                // Update hovered button index for smooth animations
                if (hovered) {
                    hoveredButtonIndex = i;
                }
                
                bool active = btn.isActive || (inputMode != INPUT_NONE && 
                    ((inputMode == INPUT_PATH_SOURCE || inputMode == INPUT_PATH_DEST) && btn.actionId == 1) ||
                    (inputMode == INPUT_BUS_ID && btn.actionId == 2) ||
                    (inputMode == INPUT_CITIZEN_CNIC && btn.actionId == 7) ||
                    (inputMode == INPUT_MEDICINE_NAME && btn.actionId == 5) ||
                    (inputMode == INPUT_PRODUCT_NAME && btn.actionId == 9) ||
                    (inputMode == INPUT_EMERGENCY_LOCATION && (btn.actionId == 6 || btn.actionId == 16)));
                
                // Draw button rectangle (simulated rounded corners with standard rect)
                sf::RectangleShape buttonRect(sf::Vector2f(BUTTON_WIDTH, BUTTON_HEIGHT));
                float buttonX = BUTTON_LEFT;
                
                // Smooth hover animation - shift and scale
                float hoverOffset = 0.0f;
                float hoverScale = 1.0f;
                if (i < 100) {
                    float hoverAlpha = buttonHoverAlpha[i];
                    hoverOffset = 2.f * hoverAlpha; // Smooth shift
                    hoverScale = 1.0f + 0.02f * hoverAlpha; // Subtle scale
                }
                
                if (hovered && !active) {
                    buttonX += hoverOffset; // Smooth shift right on hover
                }
                buttonRect.setPosition(buttonX, currentY);
                
                // Button states (Parchment style) with smooth transitions
                if (active) {
                    // ACTIVE state: Brown accent fill
                    sf::Color accentColor = sf::Color(180, 100, 60, 180); // Brown button color
                    buttonRect.setFillColor(accentColor);
                    buttonRect.setOutlineColor(sf::Color(139, 90, 43, 255)); // Dark brown outline
                    buttonRect.setOutlineThickness(3.f); // Pixel-art border
                } else if (hovered && i < 100) {
                    // HOVER state: Light parchment fill with brown border (smooth transition)
                    float hoverAlpha = buttonHoverAlpha[i];
                    sf::Uint8 glowAlpha = static_cast<sf::Uint8>(180 + 40 * hoverAlpha);
                    sf::Uint8 outlineAlpha = static_cast<sf::Uint8>(139 + 50 * hoverAlpha);
                    buttonRect.setFillColor(sf::Color(232, 212, 165, glowAlpha)); // Light parchment
                    buttonRect.setOutlineColor(sf::Color(139, 90, 43, outlineAlpha)); // Brown outline
                    buttonRect.setOutlineThickness(1.0f + 1.5f * hoverAlpha); // Smooth thickness
                } else {
                    // IDLE state: Transparent background, thin brown outline
                    buttonRect.setFillColor(sf::Color(255, 255, 255, 0));
                    buttonRect.setOutlineColor(sf::Color(139, 90, 43, 120)); // Thin brown outline
                    buttonRect.setOutlineThickness(1.f);
                }
                window->draw(buttonRect);
                
                // Draw tiny 5x5 colored square icon (color-coded)
                const float TINY_ICON_SIZE = 5.f;
                sf::RectangleShape icon(sf::Vector2f(TINY_ICON_SIZE, TINY_ICON_SIZE));
                icon.setPosition(buttonX + ICON_OFFSET, currentY + (BUTTON_HEIGHT - TINY_ICON_SIZE) / 2.f);
                icon.setFillColor(btn.iconColor);
                icon.setOutlineColor(sf::Color(btn.iconColor.r, btn.iconColor.g, btn.iconColor.b, 200));
                icon.setOutlineThickness(0.5f);
                window->draw(icon);
                
                // Draw button text with truncation to prevent overflow
                sf::Text label;
                label.setFont(uiFont);
                label.setCharacterSize(22);
                if (active) {
                    label.setFillColor(sf::Color(255, 240, 220, 255)); // Light parchment text when active
                } else if (hovered) {
                    label.setFillColor(sf::Color(80, 50, 20, 255)); // Dark brown text on hover
                } else {
                    label.setFillColor(sf::Color(100, 70, 40, 255)); // Medium brown text when idle
                }
                
                // Truncate text if it's too long to fit in button
                string displayLabel = btn.label;
                float maxTextWidth = BUTTON_WIDTH - (ICON_OFFSET + ICON_SIZE + 16.f); // Leave padding
                label.setString(displayLabel);
                sf::FloatRect textBounds = label.getLocalBounds();
                
                // If text is too wide, truncate it
                if (textBounds.width > maxTextWidth) {
                    // Try to find a good truncation point
                    while (textBounds.width > maxTextWidth && displayLabel.length() > 0) {
                        displayLabel = displayLabel.substr(0, displayLabel.length() - 1);
                        label.setString(displayLabel + "...");
                        textBounds = label.getLocalBounds();
                    }
                } else {
                    label.setString(displayLabel);
                }
                
                // Center text vertically within button
                textBounds = label.getLocalBounds();
                float textX = buttonX + ICON_OFFSET + ICON_SIZE + 8.f;
                float textY = currentY + (BUTTON_HEIGHT - textBounds.height) / 2.f - textBounds.top;
                label.setPosition(textX, textY);
                window->draw(label);
                
                currentY += BUTTON_HEIGHT + BUTTON_SPACING;
            }
            
            currentY += SECTION_SPACING; // Extra spacing between sections
        }
        
        // Restore original view
        window->setView(originalView);
        
        // Draw scroll indicator if content is scrollable
        if (sidebarMaxScroll > 0.f) {
            float scrollBarWidth = 4.f;
            float scrollBarX = xOffset + sidebarWidth - scrollBarWidth - 2.f;
            float scrollBarHeight = visibleHeight;
            float scrollThumbHeight = std::max(20.f, visibleHeight * (visibleHeight / totalContentHeight));
            float scrollThumbY = startY + (sidebarMaxScroll > 0 ? (sidebarScrollOffset / sidebarMaxScroll) * (visibleHeight - scrollThumbHeight) : 0.f);
            
            // Scroll bar background (brown theme)
            sf::RectangleShape scrollBarBg(sf::Vector2f(scrollBarWidth, scrollBarHeight));
            scrollBarBg.setPosition(scrollBarX, startY);
            scrollBarBg.setFillColor(sf::Color(200, 180, 140, 200)); // Darker parchment
            window->draw(scrollBarBg);
            
            // Scroll thumb (brown)
            sf::RectangleShape scrollThumb(sf::Vector2f(scrollBarWidth, scrollThumbHeight));
            scrollThumb.setPosition(scrollBarX, scrollThumbY);
            scrollThumb.setFillColor(sf::Color(139, 90, 43, 220)); // Brown
            window->draw(scrollThumb);
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Draws input fields and prompt text outside the sidebar on the right side of screen.
     * Displays appropriate prompts based on current input mode and renders text input boxes.
     * Includes close button for dismissing input interface.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Fixed number of UI elements to draw
     * Space Complexity: O(1) - Only creates temporary drawing objects
     * 
     * [ALGORITHM LOGIC]
     * 1. Checks if input mode is active (returns early if INPUT_NONE)
     * 2. Calculates input area position and size based on window dimensions
     * 3. Draws parchment-themed background with brown border
     * 4. Renders close button (X) in top-right corner
     * 5. Displays prompt text based on inputMode (source, destination, bus ID, etc.)
     * 6. Renders appropriate input boxes (pathSourceInput, pathDestInput, or busIdInput)
     */
    void drawInputFieldsOutsideSidebar() {
        if (inputMode == INPUT_NONE) return;
        
        sf::Vector2u winSize = window->getSize();
        float sidebarWidth = 320.f;
        float inputAreaX = sidebarWidth + 20.f; // Start after sidebar
        float inputAreaY = 20.f; // Top of screen
        float inputAreaWidth = winSize.x - inputAreaX - 20.f; // Remaining width
        float inputAreaHeight = 120.f;
        
        // Background for input area (Parchment theme)
        sf::RectangleShape inputBg(sf::Vector2f(inputAreaWidth, inputAreaHeight));
        inputBg.setPosition(inputAreaX, inputAreaY);
        inputBg.setFillColor(sf::Color(242, 227, 182, 250)); // Warm parchment
        inputBg.setOutlineColor(sf::Color(139, 90, 43, 255)); // Brown border
        inputBg.setOutlineThickness(8.f); // Pixel-art border
        window->draw(inputBg);
        
        // Draw close button (X) in top-right corner (brown theme)
        float closeButtonSize = 25.f;
        float closeButtonX = inputAreaX + inputAreaWidth - closeButtonSize - 10.f;
        float closeButtonY = inputAreaY + 8.f;
        
        // Store bounds for click detection
        inputCloseButtonBounds = sf::FloatRect(closeButtonX, closeButtonY, closeButtonSize, closeButtonSize);
        
        // Close button background (brown)
        sf::RectangleShape closeBg(sf::Vector2f(closeButtonSize, closeButtonSize));
        closeBg.setPosition(closeButtonX, closeButtonY);
        closeBg.setFillColor(sf::Color(180, 100, 60, 255)); // Brown button
        closeBg.setOutlineColor(sf::Color(139, 90, 43, 255)); // Darker brown outline
        closeBg.setOutlineThickness(2.f);
        window->draw(closeBg);
        
        // Draw X symbol - centered (light parchment text)
        if (fontLoaded) {
            sf::Text closeText;
            closeText.setFont(uiFont);
            closeText.setCharacterSize(30);
            closeText.setFillColor(sf::Color(255, 240, 220, 255)); // Light parchment text
            closeText.setString("X");
            sf::FloatRect closeTextBounds = closeText.getLocalBounds();
            float closeTextX = closeButtonX + (closeButtonSize - closeTextBounds.width) / 2.f - closeTextBounds.left;
            float closeTextY = closeButtonY + (closeButtonSize - closeTextBounds.height) / 2.f - closeTextBounds.top;
            closeText.setPosition(closeTextX, closeTextY);
            window->draw(closeText);
        }
        
        // Prompt text - properly aligned (dark brown)
        if (fontLoaded) {
            sf::Text prompt;
            prompt.setFont(uiFont);
            prompt.setCharacterSize(24);
            prompt.setStyle(sf::Text::Bold);
            prompt.setFillColor(sf::Color(80, 50, 20, 255)); // Dark brown text
            string promptText = "Enter: ";
            if (inputMode == INPUT_PATH_SOURCE) promptText = "Enter Source:";
            else if (inputMode == INPUT_PATH_DEST) promptText = "Enter Destination:";
            else if (inputMode == INPUT_BUS_ID) promptText = "Enter Bus ID:";
            else if (inputMode == INPUT_CITIZEN_CNIC) promptText = "Enter CNIC:";
            else if (inputMode == INPUT_MEDICINE_NAME) promptText = "Enter Medicine:";
            else if (inputMode == INPUT_PRODUCT_NAME) promptText = "Enter Product:";
            else if (inputMode == INPUT_EMERGENCY_LOCATION) promptText = "Enter Location:";
            else if (inputMode == INPUT_RESPONSE_TIME_LOCATION) promptText = "Enter Location:";
            else if (inputMode == INPUT_LOCATION_NEAREST_MALL) promptText = "Enter Your Location:";
            else if (inputMode == INPUT_LOCATION_NEAREST_FACILITY) promptText = "Enter Your Location:";
            else if (inputMode == INPUT_LOCATION_NEAREST_BUS) promptText = "Enter Your Location:";
            else if (inputMode == INPUT_SCHOOL_BUS_ID) promptText = "Enter Bus ID:";
            prompt.setString(promptText);
            sf::FloatRect promptBounds = prompt.getLocalBounds();
            float promptY = inputAreaY + 10.f + (promptBounds.height - promptBounds.top) / 2.f;
            prompt.setPosition(inputAreaX + 15.f, promptY);
            window->draw(prompt);
        }
        
        // Draw input boxes
        float inputX = inputAreaX + 15.f;
        float inputY = inputAreaY + 35.f;
        float inputWidth = inputAreaWidth - 30.f;
        
        if (inputMode == INPUT_PATH_SOURCE || inputMode == INPUT_PATH_DEST) {
            pathSourceInput.setSize(sf::Vector2f(inputWidth, 28.f));
            pathSourceInput.setPosition(sf::Vector2f(inputX, inputY));
            pathSourceInput.draw(window);
            
            if (inputMode == INPUT_PATH_DEST) {
                pathDestInput.setSize(sf::Vector2f(inputWidth, 28.f));
                pathDestInput.setPosition(sf::Vector2f(inputX, inputY + 35.f));
                pathDestInput.draw(window);
            }
        } else {
            busIdInput.setSize(sf::Vector2f(inputWidth, 28.f));
            busIdInput.setPosition(sf::Vector2f(inputX, inputY));
            busIdInput.draw(window);
        }
    }
    
    // ---------------------------------------------------------------------
    // Fullscreen and Zoom Controls
    // ---------------------------------------------------------------------
    /**
     * [FUNCTION PURPOSE]
     * Toggles between fullscreen and windowed display modes.
     * Stores current windowed size before switching to fullscreen for restoration.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple window mode switch
     * Space Complexity: O(1) - Only stores window size temporarily
     * 
     * [ALGORITHM LOGIC]
     * 1. Toggles isFullscreen flag
     * 2. If entering fullscreen: stores current window size, creates fullscreen window
     * 3. If exiting fullscreen: restores windowed mode with stored size
     * 4. Resets framerate limit to 60 FPS after mode change
     */
    void toggleFullscreen() {
        isFullscreen = !isFullscreen;
        
        if (isFullscreen) {
            // Store current windowed size
            sf::Vector2u size = window->getSize();
            windowedMode = sf::VideoMode(size.x, size.y);
            // Switch to fullscreen
            window->create(sf::VideoMode::getFullscreenModes()[0], 
                         "Smart City Dashboard - Islamabad",
                         sf::Style::Fullscreen);
        } else {
            // Switch back to windowed mode
            window->create(windowedMode,
                         "Smart City Dashboard - Islamabad",
                         sf::Style::Close | sf::Style::Resize);
        }
        
        window->setFramerateLimit(60);
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Adjusts map view zoom level by scaling view size by specified factor.
     * Applies zoom limits to prevent excessive zoom in/out.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple view size calculation
     * Space Complexity: O(1) - Only modifies view size
     * 
     * [PARAMETERS]
     * factor: Zoom multiplier (e.g., 1.2 for zoom in, 0.8 for zoom out)
     * 
     * [ALGORITHM LOGIC]
     * 1. Calculates new view size by multiplying current size by factor
     * 2. Clamps zoom to minimum (200x200) and maximum (5000x5000) limits
     * 3. Updates mapView size with clamped values
     */
    void zoomMap(float factor) {
        float newWidth = mapView.getSize().x * factor;
        float newHeight = mapView.getSize().y * factor;
        
        // Limit zoom levels
        if (newWidth < 200.f) {
            newWidth = 200.f;
            newHeight = 200.f;
        } else if (newWidth > 5000.f) {
            newWidth = 5000.f;
            newHeight = 5000.f;
        }
        
        mapView.setSize(newWidth, newHeight);
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Builds comprehensive menu guide overlay explaining all system features and controls.
     * Creates detailed documentation covering transport features, essential services,
     * commercial features, bonus analytics, and general controls.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Fixed number of lines to create
     * Space Complexity: O(1) - Allocates fixed-size string array (300 lines)
     * 
     * [MEMORY MANAGEMENT]
     * Allocates string array of 300 lines for menu guide content.
     * Array is passed to setOverlay() and deleted after overlay is set.
     * If allocation fails or window is null, creates error message overlay instead.
     */
    void showZoomControlsInfo() {
        // Allocate enough space for all lines (estimated ~220 lines)
        string* lines = new string[300];
        int lineIndex = 0;
        
        lines[lineIndex++] = "SMART CITY SYSTEM - COMPLETE MENU GUIDE";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "TRANSPORT SECTION";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "1. SHORTEST PATH:";
        lines[lineIndex++] = "  Purpose: Find optimal route between two stops";
        lines[lineIndex++] = "  Function: Uses Dijkstra algorithm for pathfinding";
        lines[lineIndex++] = "  Display: Animated brown path line with glowing markers";
        lines[lineIndex++] = "  Map Shows: Source (cyan), destination (gold), route path";
        lines[lineIndex++] = "  Usage: Enter source and destination stop names";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "2. TRACK BUS:";
        lines[lineIndex++] = "  Purpose: Monitor specific bus in real-time";
        lines[lineIndex++] = "  Function: Shows bus location and route on map";
        lines[lineIndex++] = "  Display: Yellow bus sprite moving along route";
        lines[lineIndex++] = "  Map Shows: Bus position, route path, stop markers";
        lines[lineIndex++] = "  Usage: Enter bus ID (e.g., B101)";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "3. SHOW ALL BUSES:";
        lines[lineIndex++] = "  Purpose: Display all active buses simultaneously";
        lines[lineIndex++] = "  Function: Tracks multiple buses at once";
        lines[lineIndex++] = "  Display: Multiple yellow bus sprites on map";
        lines[lineIndex++] = "  Map Shows: All bus positions and their routes";
        lines[lineIndex++] = "  Usage: Click button (no input required)";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "4. FIND NEAREST BUS:";
        lines[lineIndex++] = "  Purpose: Locate closest bus stop to a location";
        lines[lineIndex++] = "  Function: Calculates nearest stop using coordinates";
        lines[lineIndex++] = "  Display: Shows location marker and nearest stop";
        lines[lineIndex++] = "  Map Shows: Input location, nearest stop, distance";
        lines[lineIndex++] = "  Usage: Enter location coordinates";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "ESSENTIAL SERVICES SECTION";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "5. EMERGENCY ROUTING:";
        lines[lineIndex++] = "  Purpose: Fastest route for emergency vehicles";
        lines[lineIndex++] = "  Function: Calculates optimal emergency path";
        lines[lineIndex++] = "  Display: Bold red pulsing route with animations";
        lines[lineIndex++] = "  Map Shows: Emergency route highlighted in red";
        lines[lineIndex++] = "  Usage: Enter emergency location";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "6. EMERGENCY HOSPITAL:";
        lines[lineIndex++] = "  Purpose: Find nearest hospital for emergencies";
        lines[lineIndex++] = "  Function: Recommends best hospital automatically";
        lines[lineIndex++] = "  Display: Hospital location with route overlay";
        lines[lineIndex++] = "  Map Shows: Hospital marker and route to it";
        lines[lineIndex++] = "  Usage: Click button (automatic location)";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "7. FIND MEDICINE:";
        lines[lineIndex++] = "  Purpose: Locate pharmacies with specific medicine";
        lines[lineIndex++] = "  Function: Searches pharmacy database";
        lines[lineIndex++] = "  Display: Pharmacy locations with medicine info";
        lines[lineIndex++] = "  Map Shows: Pharmacy markers with medicine details";
        lines[lineIndex++] = "  Usage: Enter medicine name";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "8. DISPLAY FACILITIES:";
        lines[lineIndex++] = "  Purpose: Show all public facilities on map";
        lines[lineIndex++] = "  Function: Lists all facilities in overlay panel";
        lines[lineIndex++] = "  Display: Scrollable list with facility details";
        lines[lineIndex++] = "  Map Shows: Facility icons color-coded by type";
        lines[lineIndex++] = "  Usage: Click button (shows overlay panel)";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "9. FIND NEAREST FACILITY:";
        lines[lineIndex++] = "  Purpose: Locate closest facility to a location";
        lines[lineIndex++] = "  Function: Finds nearest facility by type";
        lines[lineIndex++] = "  Display: Shows facility location and route";
        lines[lineIndex++] = "  Map Shows: Location marker and nearest facility";
        lines[lineIndex++] = "  Usage: Enter location, select facility type";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "CITY DATA SECTION";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "10. CENSUS REPORT:";
        lines[lineIndex++] = "  Purpose: View population statistics by sector";
        lines[lineIndex++] = "  Function: Displays demographic data";
        lines[lineIndex++] = "  Display: Scrollable report in overlay panel";
        lines[lineIndex++] = "  Map Shows: Population data organized by sectors";
        lines[lineIndex++] = "  Usage: Click button (shows detailed report)";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "11. SEARCH CITIZEN:";
        lines[lineIndex++] = "  Purpose: Find citizen information by CNIC";
        lines[lineIndex++] = "  Function: Searches citizen database";
        lines[lineIndex++] = "  Display: ID card style display with photo";
        lines[lineIndex++] = "  Map Shows: Citizen location if available";
        lines[lineIndex++] = "  Usage: Enter citizen CNIC number";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "12. TOP SCHOOLS:";
        lines[lineIndex++] = "  Purpose: Display ranked list of best schools";
        lines[lineIndex++] = "  Function: Shows schools sorted by performance";
        lines[lineIndex++] = "  Display: School cards with logos and rankings";
        lines[lineIndex++] = "  Map Shows: School locations with rankings";
        lines[lineIndex++] = "  Usage: Click button (shows ranked list)";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "13. SCHOOL HIERARCHY:";
        lines[lineIndex++] = "  Purpose: View school organizational structure";
        lines[lineIndex++] = "  Function: Displays tree hierarchy of schools";
        lines[lineIndex++] = "  Display: Expandable tree view in overlay";
        lines[lineIndex++] = "  Map Shows: School relationships visualized";
        lines[lineIndex++] = "  Usage: Click button (expandable tree display)";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "14. POPULATION HEATMAP:";
        lines[lineIndex++] = "  Purpose: Visualize population density";
        lines[lineIndex++] = "  Function: Color-coded density visualization";
        lines[lineIndex++] = "  Display: Heatmap overlay on map (toggle)";
        lines[lineIndex++] = "  Map Shows: Color gradients showing density";
        lines[lineIndex++] = "  Usage: Click to toggle on/off";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "COMMERCIAL SECTION";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "15. FIND PRODUCT:";
        lines[lineIndex++] = "  Purpose: Locate malls selling specific product";
        lines[lineIndex++] = "  Function: Searches commercial database";
        lines[lineIndex++] = "  Display: Mall locations with product info";
        lines[lineIndex++] = "  Map Shows: Mall markers with product details";
        lines[lineIndex++] = "  Usage: Enter product name";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "16. FIND NEAREST MALL:";
        lines[lineIndex++] = "  Purpose: Locate closest shopping mall";
        lines[lineIndex++] = "  Function: Calculates nearest mall to location";
        lines[lineIndex++] = "  Display: Mall location with route";
        lines[lineIndex++] = "  Map Shows: Location marker and nearest mall";
        lines[lineIndex++] = "  Usage: Enter location coordinates";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "BONUS ANALYTICS SECTION";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "17. TRAFFIC CONGESTION:";
        lines[lineIndex++] = "  Purpose: Analyze traffic flow patterns";
        lines[lineIndex++] = "  Function: Visualizes congestion levels";
        lines[lineIndex++] = "  Display: Color-coded traffic overlay (toggle)";
        lines[lineIndex++] = "  Map Shows: Road segments colored by congestion";
        lines[lineIndex++] = "  Usage: Click to toggle visualization";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "18. RESOURCE OPTIMIZER:";
        lines[lineIndex++] = "  Purpose: Optimize resource allocation";
        lines[lineIndex++] = "  Function: Analyzes resource distribution";
        lines[lineIndex++] = "  Display: Resource allocation overlay (toggle)";
        lines[lineIndex++] = "  Map Shows: Resource distribution visualization";
        lines[lineIndex++] = "  Usage: Click to toggle analysis";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "19. RESPONSE TIME CALC:";
        lines[lineIndex++] = "  Purpose: Calculate emergency response times";
        lines[lineIndex++] = "  Function: Estimates response time to location";
        lines[lineIndex++] = "  Display: Response time data in overlay";
        lines[lineIndex++] = "  Map Shows: Response time zones";
        lines[lineIndex++] = "  Usage: Enter location for calculation";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "20. CITY STATISTICS:";
        lines[lineIndex++] = "  Purpose: View comprehensive city statistics";
        lines[lineIndex++] = "  Function: Displays city-wide metrics";
        lines[lineIndex++] = "  Display: Statistics dashboard in overlay";
        lines[lineIndex++] = "  Map Shows: Statistical data visualization";
        lines[lineIndex++] = "  Usage: Click button (shows dashboard)";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "21. ROUTE EFFICIENCY:";
        lines[lineIndex++] = "  Purpose: Analyze route efficiency metrics";
        lines[lineIndex++] = "  Function: Evaluates route performance";
        lines[lineIndex++] = "  Display: Efficiency overlay on map (toggle)";
        lines[lineIndex++] = "  Map Shows: Route efficiency color coding";
        lines[lineIndex++] = "  Usage: Click to toggle visualization";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "22. SERVICE COVERAGE:";
        lines[lineIndex++] = "  Purpose: Analyze service area coverage";
        lines[lineIndex++] = "  Function: Visualizes service reach";
        lines[lineIndex++] = "  Display: Coverage overlay on map (toggle)";
        lines[lineIndex++] = "  Map Shows: Service coverage zones";
        lines[lineIndex++] = "  Usage: Click to toggle analysis";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "SYSTEM SECTION";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "23. TOGGLE CONNECTIONS:";
        lines[lineIndex++] = "  Purpose: Show/hide building connections";
        lines[lineIndex++] = "  Function: Toggles connection lines display";
        lines[lineIndex++] = "  Display: Connection lines between buildings";
        lines[lineIndex++] = "  Map Shows: Visual connections (toggle)";
        lines[lineIndex++] = "  Usage: Click to toggle on/off";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "24. AIRPORT/RAIL INTEGRATION:";
        lines[lineIndex++] = "  Purpose: Show transport integration points";
        lines[lineIndex++] = "  Function: Displays integration visualization";
        lines[lineIndex++] = "  Display: Integration overlay (toggle)";
        lines[lineIndex++] = "  Map Shows: Airport/rail connection points";
        lines[lineIndex++] = "  Usage: Click to toggle visualization";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "25. CLEAR ALL VISUALIZATIONS:";
        lines[lineIndex++] = "  Purpose: Reset all active visualizations";
        lines[lineIndex++] = "  Function: Clears paths, overlays, and states";
        lines[lineIndex++] = "  Display: Removes all map overlays";
        lines[lineIndex++] = "  Map Shows: Clean map view";
        lines[lineIndex++] = "  Usage: Click to clear everything";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "26. EXIT:";
        lines[lineIndex++] = "  Purpose: Close the application";
        lines[lineIndex++] = "  Function: Exits Smart City System";
        lines[lineIndex++] = "  Display: Closes window";
        lines[lineIndex++] = "  Usage: Click to exit";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "GENERAL CONTROLS";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "TAB Key: Toggle sidebar visibility";
        lines[lineIndex++] = "ESC Key: Close overlays and clear inputs";
        lines[lineIndex++] = "WASD/Arrow Keys: Pan camera on map";
        lines[lineIndex++] = "Mouse Wheel: Zoom in/out on map";
        lines[lineIndex++] = "Ctrl + Mouse Wheel: Zoom overlay content";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "ZOOM CONTROLS (Right Side Panel)";
        lines[lineIndex++] = "========================================";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "ZOOM + Button:";
        lines[lineIndex++] = "  Purpose: Zoom in to see map details";
        lines[lineIndex++] = "  Function: Increases zoom by 20% per click";
        lines[lineIndex++] = "  Display: Adjusts map view camera";
        lines[lineIndex++] = "  Usage: Click button or use mouse wheel";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "ZOOM - Button:";
        lines[lineIndex++] = "  Purpose: Zoom out to see wider area";
        lines[lineIndex++] = "  Function: Decreases zoom by 20% per click";
        lines[lineIndex++] = "  Display: Adjusts map view camera";
        lines[lineIndex++] = "  Usage: Click button or use mouse wheel";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "FULL/WINDOW Button:";
        lines[lineIndex++] = "  Purpose: Toggle display mode";
        lines[lineIndex++] = "  Function: Switches between fullscreen/windowed";
        lines[lineIndex++] = "  Display: Shows 'Full' in windowed, 'Window' in fullscreen";
        lines[lineIndex++] = "  Usage: Click to toggle (also F11 key)";
        lines[lineIndex++] = "";
        lines[lineIndex++] = "INFO Button: Displays this comprehensive guide";
        lines[lineIndex++] = "";
        
        // Safety check: ensure we don't exceed array bounds
        if (lineIndex >= 300) {
            lineIndex = 299; // Cap at last valid index (0-299)
        }
        
        // Verify lines array is valid and window exists before passing to setOverlay
        if (lines && lineIndex > 0 && window) {
            setOverlay("Smart City System - Complete Menu Guide", lines, lineIndex, OVERLAY_INFO);
        } else {
            // Fallback: create a simple error message
            if (window) {
                string* errorLines = new string[1];
                errorLines[0] = "Error: Could not load menu guide information.";
                setOverlay("Error", errorLines, 1, OVERLAY_ERROR);
                delete[] errorLines;
            }
        }
        delete[] lines;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Renders zoom control buttons on the right side of the screen.
     * Displays Zoom In (+), Zoom Out (-), Fullscreen toggle, and Info button.
     * Uses parchment theme matching sidebar design.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Fixed number of buttons to draw
     * Space Complexity: O(1) - Only creates temporary drawing objects
     * 
     * [ALGORITHM LOGIC]
     * 1. Calculates button positions on right side of window
     * 2. Draws each button with parchment background and brown border
     * 3. Renders button text centered within each button
     * 4. Stores button bounds for click detection in handleEvents()
     * 5. Uses consistent parchment theme colors throughout
     */
    void drawZoomControls() {
        sf::Vector2u winSize = window->getSize();
        float rightX = winSize.x - 100.f;
        float topY = 20.f;
        float buttonWidth = 80.f;
        float buttonHeight = 35.f;
        float spacing = 10.f;
        
        // Parchment theme colors (matching sidebar)
        sf::Color parchmentBg(232, 212, 165, 250);      // Light parchment background
        sf::Color brownBorder(139, 90, 43, 255);        // Brown border
        sf::Color darkBrownText(80, 50, 20, 255);       // Dark brown text
        sf::Color mediumBrownText(100, 70, 40, 255);    // Medium brown text (idle)
        
        // Zoom In Button
        sf::RectangleShape zoomInBtn(sf::Vector2f(buttonWidth, buttonHeight));
        zoomInBtn.setPosition(rightX, topY);
        zoomInBtn.setFillColor(parchmentBg);
        zoomInBtn.setOutlineColor(brownBorder);
        zoomInBtn.setOutlineThickness(3.f); // Pixel-art border
        window->draw(zoomInBtn);
        
        sf::Text zoomInText("Zoom +", uiFont, 14);
        zoomInText.setFillColor(darkBrownText);
        sf::FloatRect zoomInTextBounds = zoomInText.getLocalBounds();
        float zoomInTextX = rightX + (buttonWidth - zoomInTextBounds.width) / 2.f - zoomInTextBounds.left;
        float zoomInTextY = topY + (buttonHeight - zoomInTextBounds.height) / 2.f - zoomInTextBounds.top;
        zoomInText.setPosition(zoomInTextX, zoomInTextY);
        window->draw(zoomInText);
        
        // Store bounds for click detection
        zoomInButtonBounds = sf::FloatRect(rightX, topY, buttonWidth, buttonHeight);
        
        // Zoom Out Button
        sf::RectangleShape zoomOutBtn(sf::Vector2f(buttonWidth, buttonHeight));
        zoomOutBtn.setPosition(rightX, topY + buttonHeight + spacing);
        zoomOutBtn.setFillColor(parchmentBg);
        zoomOutBtn.setOutlineColor(brownBorder);
        zoomOutBtn.setOutlineThickness(3.f); // Pixel-art border
        window->draw(zoomOutBtn);
        
        sf::Text zoomOutText("Zoom -", uiFont, 14);
        zoomOutText.setFillColor(darkBrownText);
        sf::FloatRect zoomOutTextBounds = zoomOutText.getLocalBounds();
        float zoomOutTextX = rightX + (buttonWidth - zoomOutTextBounds.width) / 2.f - zoomOutTextBounds.left;
        float zoomOutTextY = topY + buttonHeight + spacing + (buttonHeight - zoomOutTextBounds.height) / 2.f - zoomOutTextBounds.top;
        zoomOutText.setPosition(zoomOutTextX, zoomOutTextY);
        window->draw(zoomOutText);
        
        // Store bounds for click detection
        zoomOutButtonBounds = sf::FloatRect(rightX, topY + buttonHeight + spacing, buttonWidth, buttonHeight);
        
        // Fullscreen Toggle Button
        sf::RectangleShape fullscreenBtn(sf::Vector2f(buttonWidth, buttonHeight));
        fullscreenBtn.setPosition(rightX, topY + (buttonHeight + spacing) * 2);
        fullscreenBtn.setFillColor(parchmentBg);
        fullscreenBtn.setOutlineColor(brownBorder);
        fullscreenBtn.setOutlineThickness(3.f); // Pixel-art border
        window->draw(fullscreenBtn);
        
        sf::Text fullscreenText(isFullscreen ? "Window" : "Full", uiFont, 14);
        fullscreenText.setFillColor(darkBrownText);
        sf::FloatRect fullscreenTextBounds = fullscreenText.getLocalBounds();
        float fullscreenTextX = rightX + (buttonWidth - fullscreenTextBounds.width) / 2.f - fullscreenTextBounds.left;
        float fullscreenTextY = topY + (buttonHeight + spacing) * 2 + (buttonHeight - fullscreenTextBounds.height) / 2.f - fullscreenTextBounds.top;
        fullscreenText.setPosition(fullscreenTextX, fullscreenTextY);
        window->draw(fullscreenText);
        
        // Store bounds for click detection
        fullscreenButtonBounds = sf::FloatRect(rightX, topY + (buttonHeight + spacing) * 2, buttonWidth, buttonHeight);
        
        // Info Button
        sf::RectangleShape infoBtn(sf::Vector2f(buttonWidth, buttonHeight));
        infoBtn.setPosition(rightX, topY + (buttonHeight + spacing) * 3);
        infoBtn.setFillColor(parchmentBg);
        infoBtn.setOutlineColor(brownBorder);
        infoBtn.setOutlineThickness(3.f); // Pixel-art border
        window->draw(infoBtn);
        
        sf::Text infoText("Info", uiFont, 14);
        infoText.setFillColor(darkBrownText);
        sf::FloatRect infoTextBounds = infoText.getLocalBounds();
        float infoTextX = rightX + (buttonWidth - infoTextBounds.width) / 2.f - infoTextBounds.left;
        float infoTextY = topY + (buttonHeight + spacing) * 3 + (buttonHeight - infoTextBounds.height) / 2.f - infoTextBounds.top;
        infoText.setPosition(infoTextX, infoTextY);
        window->draw(infoText);
        
        // Store bounds for click detection
        infoButtonBounds = sf::FloatRect(rightX, topY + (buttonHeight + spacing) * 3, buttonWidth, buttonHeight);
    }
    
    // ---------------------------------------------------------------------
    // Tree System
    // ---------------------------------------------------------------------
    /**
     * [FUNCTION PURPOSE]
     * Generates random tree placements across the map for decorative purposes.
     * Creates 300 tree positions with random coordinates, tree types, and scales.
     * Uses pseudo-random number generator seeded with current time.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - n = targetTreeCount (300 trees)
     * Space Complexity: O(n) - Allocates TreePlacement array
     * 
     * [ALGORITHM LOGIC]
     * 1. Expands trees array if capacity is insufficient
     * 2. Uses linear congruential generator for pseudo-random numbers
     * 3. Generates random X, Y coordinates within map bounds (0-2000)
     * 4. Selects random tree index (0-26) from available tree textures
     * 5. Assigns random scale factor (0.7 to 1.3) for visual variety
     * 
     * [MEMORY MANAGEMENT]
     * Allocates or expands trees array to accommodate targetTreeCount.
     * Copies existing trees if reallocating. Old array is deleted.
     */
    void generateTreePlacements() {
        // Generate random tree placements across the map
        // Map area: 0 to 2000 in both X and Y (matching coordinate system from stops.csv)
        const int targetTreeCount = 300; // Increased tree count for better coverage
        const float mapMinX = 0.f;
        const float mapMaxX = 2000.f;
        const float mapMinY = 0.f;
        const float mapMaxY = 2000.f;
        
        // Simple pseudo-random seed based on time
        unsigned int seed = static_cast<unsigned int>(time(nullptr));
        
        // Expand trees array if needed
        if (treesCapacity < targetTreeCount) {
            int newCapacity = targetTreeCount;
            TreePlacement* newTrees = new TreePlacement[newCapacity];
            if (trees) {
                for (int i = 0; i < treesCount; i++) {
                    newTrees[i] = trees[i];
                }
                delete[] trees;
            }
            trees = newTrees;
            treesCapacity = newCapacity;
        }
        
        treesCount = 0;
        for (int i = 0; i < targetTreeCount; i++) {
            // Simple linear congruential generator for pseudo-random numbers
            seed = seed * 1103515245 + 12345;
            float randX = static_cast<float>(seed % 10000) / 10000.f;
            seed = seed * 1103515245 + 12345;
            float randY = static_cast<float>(seed % 10000) / 10000.f;
            seed = seed * 1103515245 + 12345;
            float randScale = static_cast<float>(seed % 10000) / 10000.f;
            seed = seed * 1103515245 + 12345;
            int randTree = seed % 27;
            
            trees[treesCount].x = mapMinX + randX * (mapMaxX - mapMinX);
            trees[treesCount].y = mapMinY + randY * (mapMaxY - mapMinY);
            trees[treesCount].treeIndex = randTree;
            trees[treesCount].scale = 0.7f + randScale * 0.6f; // Scale between 0.7 and 1.3
            treesCount++;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Placeholder function for drawing trees. Tree rendering from assets/trees/
     * has been removed - only sprites from assets/sprites/ are currently drawn.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - No operations performed
     * Space Complexity: O(1) - No memory allocation
     * 
     * [NOTE]
     * This function is intentionally empty. Tree rendering functionality
     * may be restored in future versions if needed.
     */
    void drawTrees() {
    }
};

#endif // CITYRENDERER_H

