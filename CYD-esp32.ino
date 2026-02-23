#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

// ============================================================================
// HARDWARE CONFIGURATION
// ============================================================================

#define XPT2046_IRQ  36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK  25
#define XPT2046_CS   33

constexpr uint8_t SCREEN_ROTATION = 1;
constexpr uint16_t SCREEN_WIDTH   = 320;
constexpr uint16_t SCREEN_HEIGHT  = 240;

// ============================================================================
// PROFESSIONAL COLOR PALETTE - RGB565
// ============================================================================

namespace Colors {
    // Primary Brand Colors
    constexpr uint16_t TRIOE_NAVY      = 0x0014;  // Deep navy blue
    constexpr uint16_t TRIOE_BLUE      = 0x001F;  // Pure blue
    constexpr uint16_t TRIOE_LIGHT     = 0x4E9F;  // Light blue accent
    
    // Secondary Colors
    constexpr uint16_t WHITE           = 0xFFFF;
    constexpr uint16_t BLACK           = 0x0000;
    constexpr uint16_t SILVER          = 0xC618;
    constexpr uint16_t LIGHT_GRAY      = 0xE71C;
    constexpr uint16_t DARK_GRAY       = 0x528A;
    
    // Accent Colors - Darker Purple Variants
    constexpr uint16_t PARALLAX_PURPLE = 0x4010;  // Darker, richer purple
    constexpr uint16_t PURPLE_ACCENT   = 0x780F;  // Lighter purple for accents
    constexpr uint16_t ACCENT_ORANGE   = 0xFD20;
    constexpr uint16_t SUCCESS_GREEN   = 0x07E0;
    constexpr uint16_t HOVER_HIGHLIGHT = 0x8410;
}

// ============================================================================
// UI LAYOUT & ZONES
// ============================================================================

namespace Layout {
    // Header
    constexpr uint16_t HEADER_HEIGHT = 65;
    constexpr int16_t HEADER_LOGO_X = 40;      // Logo position in header
    constexpr int16_t HEADER_LOGO_Y = 32;      // Centered vertically
    constexpr uint8_t HEADER_LOGO_SIZE = 18;   // Logo size
    constexpr int16_t HEADER_TEXT_X = 180;     // Text position (centered considering logo)
    constexpr int16_t HEADER_TEXT_Y = 32;      // Same vertical position as logo
    
    // Status Bar
    constexpr uint16_t STATUS_BAR_HEIGHT = 25;
    constexpr int16_t STATUS_TEXT_Y = 78;
    
    // Logo Display Zones
    constexpr int16_t LOGO_MAIN_X = 80;
    constexpr int16_t LOGO_MAIN_Y = 150;
    constexpr uint8_t LOGO_MAIN_SIZE = 45;
    
    constexpr int16_t LOGO_ALT_X = 240;
    constexpr int16_t LOGO_ALT_Y = 150;
    constexpr uint8_t LOGO_ALT_SIZE = 40;
    
    // Touch Zones
    constexpr int16_t LEFT_ZONE_END = 160;
    constexpr int16_t RIGHT_ZONE_START = 160;
    
    // Footer
    constexpr int16_t FOOTER_Y = 220;
}

// ============================================================================
// LOGO CONSTANTS
// ============================================================================

namespace LogoConfig {
    constexpr uint8_t STROKE_THICKNESS = 3;  // Uniform thickness for all logos
    constexpr uint8_t T_BEAM_THICKNESS = 3;  // T-beam thickness
    constexpr uint8_t MARGIN_INNER = 6;      // Inner margin for T-beam
}

// ============================================================================
// ANIMATION SETTINGS
// ============================================================================

namespace Animation {
    constexpr uint8_t FADE_STEPS = 10;
    constexpr uint8_t FADE_DELAY = 20;
    constexpr uint16_t TRANSITION_DELAY = 300;
}

// ============================================================================
// GLOBAL OBJECTS
// ============================================================================

TFT_eSPI tft = TFT_eSPI();
SPIClass touchscreenSPI = SPIClass(VSPI);
XPT2046_Touchscreen touchscreen(XPT2046_CS, XPT2046_IRQ);

// ============================================================================
// STATE MANAGEMENT
// ============================================================================

enum class DisplayMode {
    LIGHT_MODE,
    DARK_MODE,
    PURPLE_MODE
};

class UIState {
private:
    DisplayMode currentMode;
    bool isAnimating;
    unsigned long lastInteraction;
    
public:
    UIState() : currentMode(DisplayMode::LIGHT_MODE), isAnimating(false), lastInteraction(0) {}
    
    void cycleModeForward() {
        switch(currentMode) {
            case DisplayMode::LIGHT_MODE:
                currentMode = DisplayMode::DARK_MODE;
                break;
            case DisplayMode::DARK_MODE:
                currentMode = DisplayMode::PURPLE_MODE;
                break;
            case DisplayMode::PURPLE_MODE:
                currentMode = DisplayMode::LIGHT_MODE;
                break;
        }
        lastInteraction = millis();
    }
    
    void cycleModeBackward() {
        switch(currentMode) {
            case DisplayMode::LIGHT_MODE:
                currentMode = DisplayMode::PURPLE_MODE;
                break;
            case DisplayMode::PURPLE_MODE:
                currentMode = DisplayMode::DARK_MODE;
                break;
            case DisplayMode::DARK_MODE:
                currentMode = DisplayMode::LIGHT_MODE;
                break;
        }
        lastInteraction = millis();
    }
    
    DisplayMode getMode() const { return currentMode; }
    void setAnimating(bool state) { isAnimating = state; }
    bool getAnimating() const { return isAnimating; }
    unsigned long getLastInteraction() const { return lastInteraction; }
    
    uint16_t getBackgroundColor() const {
        switch(currentMode) {
            case DisplayMode::LIGHT_MODE: return Colors::WHITE;
            case DisplayMode::DARK_MODE: return Colors::TRIOE_NAVY;
            case DisplayMode::PURPLE_MODE: return Colors::PARALLAX_PURPLE;
            default: return Colors::WHITE;
        }
    }
    
    uint16_t getAccentColor() const {
        switch(currentMode) {
            case DisplayMode::LIGHT_MODE: return Colors::TRIOE_BLUE;
            case DisplayMode::DARK_MODE: return Colors::WHITE;
            case DisplayMode::PURPLE_MODE: return Colors::PURPLE_ACCENT;
            default: return Colors::TRIOE_BLUE;
        }
    }
    
    uint16_t getLogoColor() const {
        switch(currentMode) {
            case DisplayMode::LIGHT_MODE: return Colors::TRIOE_NAVY;
            case DisplayMode::DARK_MODE: return Colors::WHITE;
            case DisplayMode::PURPLE_MODE: return Colors::WHITE;
            default: return Colors::TRIOE_NAVY;
        }
    }
    
    uint16_t getTextColor() const {
        switch(currentMode) {
            case DisplayMode::LIGHT_MODE: return Colors::DARK_GRAY;
            case DisplayMode::DARK_MODE: return Colors::LIGHT_GRAY;
            case DisplayMode::PURPLE_MODE: return Colors::WHITE;
            default: return Colors::DARK_GRAY;
        }
    }
    
    uint16_t getSecondaryLogoColor() const {
        switch(currentMode) {
            case DisplayMode::LIGHT_MODE: return Colors::TRIOE_NAVY;
            case DisplayMode::DARK_MODE: return Colors::WHITE;
            case DisplayMode::PURPLE_MODE: return Colors::PURPLE_ACCENT;
            default: return Colors::TRIOE_NAVY;
        }
    }
    
    const char* getModeName() const {
        switch(currentMode) {
            case DisplayMode::LIGHT_MODE: return "LIGHT MODE";
            case DisplayMode::DARK_MODE: return "DARK MODE";
            case DisplayMode::PURPLE_MODE: return "PURPLE MODE";
            default: return "UNKNOWN";
        }
    }
};

UIState uiState;

// ============================================================================
// FUNCTION DECLARATIONS
// ============================================================================

void initializeHardware();
void displayBootSequence();
void renderMainInterface();
void renderHeader();
void renderStatusBar();
void renderContent();
void renderFooter();
void drawTrioeLogo(int16_t x, int16_t y, uint8_t size, uint16_t color);
void drawTrioeText(int16_t x, int16_t y, uint8_t textSize, uint16_t color);
void handleTouchInput();
void showTouchFeedback(int16_t x, int16_t y);
void transitionToMode();

// ============================================================================
// SETUP & LOOP
// ============================================================================

void setup() {
    Serial.begin(115200);
    delay(100);
    Serial.println(F("\n╔════════════════════════════════════╗"));
    Serial.println(F("║   TRIOE NODE INTERFACE v2.0.3     ║"));
    Serial.println(F("║   Professional Edition             ║"));
    Serial.println(F("╚════════════════════════════════════╝\n"));
    
    initializeHardware();
    displayBootSequence();
    
    Serial.println(F("✓ System ready for interaction\n"));
}

void loop() {
    handleTouchInput();
}

// ============================================================================
// INITIALIZATION
// ============================================================================

void initializeHardware() {
    Serial.println(F("► Initializing hardware..."));
    
    // Display
    tft.init();
    tft.setRotation(SCREEN_ROTATION);
    tft.fillScreen(Colors::BLACK);
    Serial.println(F("  ✓ Display initialized (320x240)"));
    
    // Touchscreen
    touchscreenSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
    touchscreen.begin(touchscreenSPI);
    touchscreen.setRotation(SCREEN_ROTATION);
    Serial.println(F("  ✓ Touchscreen initialized"));
}

// ============================================================================
// BOOT SEQUENCE
// ============================================================================

void displayBootSequence() {
    Serial.println(F("\n► Displaying boot sequence..."));
    
    tft.fillScreen(Colors::TRIOE_NAVY);
    
    // Animate logo appearance
    for(int i = 0; i <= 50; i += 5) {
        tft.fillScreen(Colors::TRIOE_NAVY);
        drawTrioeLogo(SCREEN_WIDTH/2 - 30, SCREEN_HEIGHT/2 - 20, i, Colors::WHITE);
        delay(50);
    }
    
    // Show company name - properly aligned
    tft.setTextColor(Colors::WHITE);
    tft.setTextDatum(ML_DATUM);  // Middle-left alignment
    tft.drawString("TRIOE", SCREEN_WIDTH/2 + 30, SCREEN_HEIGHT/2 - 20, 4);
    
    delay(500);
    
    // Status messages
    tft.setTextColor(Colors::LIGHT_GRAY);
    tft.setTextDatum(MC_DATUM);
    tft.drawString("INITIALIZING SYSTEMS...", SCREEN_WIDTH/2, SCREEN_HEIGHT/2 + 40, 2);
    delay(800);
    
    tft.fillRect(0, SCREEN_HEIGHT/2 + 30, SCREEN_WIDTH, 30, Colors::TRIOE_NAVY);
    tft.setTextColor(Colors::SUCCESS_GREEN);
    tft.drawString("READY", SCREEN_WIDTH/2, SCREEN_HEIGHT/2 + 40, 2);
    delay(600);
    
    Serial.println(F("  ✓ Boot sequence complete\n"));
    
    renderMainInterface();
}

// ============================================================================
// UI RENDERING
// ============================================================================

void renderMainInterface() {
    Serial.println(F("► Rendering interface..."));
    
    tft.fillScreen(uiState.getBackgroundColor());
    
    renderHeader();
    renderStatusBar();
    renderContent();
    renderFooter();
    
    Serial.println(F("  ✓ Interface rendered"));
}

void renderHeader() {
    uint16_t headerBg = (uiState.getMode() == DisplayMode::LIGHT_MODE) ? 
                        Colors::TRIOE_NAVY : Colors::WHITE;
    uint16_t headerText = (uiState.getMode() == DisplayMode::LIGHT_MODE) ? 
                          Colors::WHITE : Colors::TRIOE_NAVY;
    
    // Header background
    tft.fillRect(0, 0, SCREEN_WIDTH, Layout::HEADER_HEIGHT, headerBg);
    
    // Draw TRIOE logo on the left
    drawTrioeLogo(Layout::HEADER_LOGO_X, Layout::HEADER_LOGO_Y, 
                  Layout::HEADER_LOGO_SIZE, headerText);
    
    // Draw "PARALLAX EDUTECH" centered in remaining space
    // Logo takes up roughly 0-80px, so center text in 80-320px space
    tft.setTextColor(headerText);
    tft.setTextDatum(MC_DATUM);  // Middle-center alignment
    tft.drawString("PARALLAX EDUTECH", Layout::HEADER_TEXT_X, Layout::HEADER_TEXT_Y, 4);
    
    // Separator line
    tft.drawFastHLine(0, Layout::HEADER_HEIGHT - 1, SCREEN_WIDTH, 
                      uiState.getAccentColor());
}

void renderStatusBar() {
    // Status bar background
    tft.fillRect(0, Layout::HEADER_HEIGHT, SCREEN_WIDTH, 
                 Layout::STATUS_BAR_HEIGHT, uiState.getBackgroundColor());
    
    // Current mode indicator
    tft.setTextColor(uiState.getTextColor());
    tft.setTextDatum(MC_DATUM);
    tft.drawString(uiState.getModeName(), SCREEN_WIDTH/2, Layout::STATUS_TEXT_Y, 2);
    
    // Mode indicators (dots)
    uint16_t dotColor;
    for(int i = 0; i < 3; i++) {
        int x = SCREEN_WIDTH/2 - 20 + (i * 20);
        if((i == 0 && uiState.getMode() == DisplayMode::LIGHT_MODE) ||
           (i == 1 && uiState.getMode() == DisplayMode::DARK_MODE) ||
           (i == 2 && uiState.getMode() == DisplayMode::PURPLE_MODE)) {
            dotColor = uiState.getAccentColor();
        } else {
            dotColor = Colors::DARK_GRAY;
        }
        tft.fillCircle(x, 95, 4, dotColor);
    }
}

void renderContent() {
    // Left logo zone with text
    drawTrioeLogo(Layout::LOGO_MAIN_X - 25, Layout::LOGO_MAIN_Y, 
                  Layout::LOGO_MAIN_SIZE, uiState.getLogoColor());
    
    // Draw text to the right of logo
    tft.setTextColor(uiState.getLogoColor());
    tft.setTextDatum(ML_DATUM);  // Middle-left alignment
    tft.drawString("TRIOE", Layout::LOGO_MAIN_X + 30, Layout::LOGO_MAIN_Y, 4);
    
    // Right logo zone (inverted circle)
    uint16_t invertedColor = (uiState.getMode() == DisplayMode::LIGHT_MODE) ? 
                             Colors::WHITE : 
                             (uiState.getMode() == DisplayMode::DARK_MODE) ? 
                             Colors::TRIOE_NAVY : Colors::PARALLAX_PURPLE;
    
    uint16_t invertedBg = (uiState.getMode() == DisplayMode::LIGHT_MODE) ? 
                          Colors::TRIOE_NAVY : 
                          (uiState.getMode() == DisplayMode::DARK_MODE) ? 
                          Colors::WHITE : Colors::WHITE;
    
    tft.fillCircle(Layout::LOGO_ALT_X, Layout::LOGO_ALT_Y, 55, invertedBg);
    drawTrioeLogo(Layout::LOGO_ALT_X, Layout::LOGO_ALT_Y, 
                  Layout::LOGO_ALT_SIZE, invertedColor);
    
    // Interaction hints
    tft.setTextColor(uiState.getTextColor());
    tft.setTextDatum(MC_DATUM);
    tft.drawString("< PREV", 80, 205, 2);
    tft.drawString("NEXT >", 240, 205, 2);
}

void renderFooter() {
    tft.setTextColor(uiState.getTextColor());
    tft.setTextDatum(MC_DATUM);
    tft.drawString("Touch left or right to change mode", SCREEN_WIDTH/2, Layout::FOOTER_Y, 1);
}

void drawTrioeLogo(int16_t x, int16_t y, uint8_t size, uint16_t color) {
    // Draw uniform diamond outline
    for(uint8_t i = 0; i < LogoConfig::STROKE_THICKNESS; i++) {
        int16_t offset = i;
        int16_t s = size - offset;
        
        // Top edge
        tft.drawLine(x - s, y, x, y - s, color);
        // Right edge
        tft.drawLine(x, y - s, x + s, y, color);
        // Bottom edge
        tft.drawLine(x + s, y, x, y + s, color);
        // Left edge
        tft.drawLine(x, y + s, x - s, y, color);
    }
    
    // Calculate T-beam dimensions
    int16_t beamWidth = (size * 2) - (LogoConfig::MARGIN_INNER * 2);
    int16_t beamHeight = size - LogoConfig::MARGIN_INNER;
    
    // Draw horizontal T-beam (top bar)
    int16_t hBeamX = x - size + LogoConfig::MARGIN_INNER;
    int16_t hBeamY = y - (LogoConfig::T_BEAM_THICKNESS / 2);
    tft.fillRect(hBeamX, hBeamY, beamWidth, LogoConfig::T_BEAM_THICKNESS, color);
    
    // Draw vertical T-beam (stem)
    int16_t vBeamX = x - (LogoConfig::T_BEAM_THICKNESS / 2);
    int16_t vBeamY = y;
    tft.fillRect(vBeamX, vBeamY, LogoConfig::T_BEAM_THICKNESS, beamHeight, color);
}

void drawTrioeText(int16_t x, int16_t y, uint8_t textSize, uint16_t color) {
    tft.setTextColor(color);
    tft.setTextDatum(ML_DATUM);
    tft.drawString("TRIOE", x, y, textSize);
}

// ============================================================================
// TOUCH INTERACTION
// ============================================================================

void handleTouchInput() {
    static unsigned long lastTouchTime = 0;
    unsigned long currentTime = millis();
    
    if(touchscreen.touched()) {
        if(currentTime - lastTouchTime > 250) {
            TS_Point p = touchscreen.getPoint();
            
            // Map touch coordinates to screen
            int16_t touchX = map(p.x, 200, 3700, 0, SCREEN_WIDTH);
            int16_t touchY = map(p.y, 240, 3800, 0, SCREEN_HEIGHT);
            
            Serial.print(F("Touch: X="));
            Serial.print(touchX);
            Serial.print(F(" Y="));
            Serial.println(touchY);
            
            // Show visual feedback
            showTouchFeedback(touchX, touchY);
            
            // Determine action based on touch zone
            if(touchX < Layout::LEFT_ZONE_END) {
                Serial.println(F("► Left zone: Previous mode"));
                uiState.cycleModeBackward();
            } else {
                Serial.println(F("► Right zone: Next mode"));
                uiState.cycleModeForward();
            }
            
            transitionToMode();
            
            lastTouchTime = currentTime;
        }
        
        // Wait for release
        while(touchscreen.touched()) {
            delay(10);
        }
    }
}

void showTouchFeedback(int16_t x, int16_t y) {
    // Ripple effect
    for(int r = 5; r < 25; r += 5) {
        tft.drawCircle(x, y, r, uiState.getAccentColor());
        delay(30);
    }
}

void transitionToMode() {
    Serial.print(F("► Transitioning to: "));
    Serial.println(uiState.getModeName());
    
    // Smooth transition
    delay(Animation::TRANSITION_DELAY);
    renderMainInterface();
}

// ============================================================================
// END OF CODE
// ============================================================================