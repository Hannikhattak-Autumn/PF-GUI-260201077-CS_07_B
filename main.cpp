#include <string>
#include "raylib.h"

const int GRID_ROWS = 24;
const int GRID_COLS = 24;
const int NUM_COLORS = 10;

const int WINDOW_WIDTH = 960;
const int WINDOW_HEIGHT = 680;
const int OUTER_MARGIN = 14;
const int INNER_PAD = 14;
const int BOX_GAP = 12;

const int HEADER_HEIGHT = 72;
const int FOOTER_HEIGHT = 42;
const int CELL_SIZE = 18;
const int CANVAS_PAD = 13;
const int CANVAS_LABEL_H = 28;

Color getColorFromCode(int code) {
    Color result = {0, 0, 0, 255};
    switch (code) {
        case 0:
            result = {11, 19, 43, 255};
            break;
        case 1:
            result = {253, 230, 138, 255};
            break;
        case 2:
            result = {245, 158, 11, 255};
            break;
        case 3:
            result = {241, 245, 249, 255};
            break;
        case 4:
            result = {220, 38, 38, 255};
            break;
        case 5:
            result = {100, 116, 139, 255};
            break;
        case 6:
            result = {51, 65, 85, 255};
            break;
        case 7:
            result = {29, 78, 216, 255};
            break;
        case 8:
            result = {56, 189, 248, 255};
            break;
        case 9:
            result = {234, 88, 12, 255};
            break;
        default:
            result = {255, 0, 255, 255};
            break;
    }
    return result;
}

void countPixels(const int grid[GRID_ROWS][GRID_COLS], int counts[NUM_COLORS]) {
    for (int i = 0; i < NUM_COLORS; i++) {
        counts[i] = 0;
    }

    for (int row = 0; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            int code = grid[row][col];
            if (code >= 0 && code < NUM_COLORS) {
                counts[code]++;
            }
        }
    }
}

int countArtworkPixels(const int counts[NUM_COLORS]) {
    int total = 0;
    for (int i = 1; i < NUM_COLORS; i++) {
        total += counts[i];
    }
    return total;
}

int countColorsUsed(const int counts[NUM_COLORS]) {
    int used = 0;
    for (int i = 0; i < NUM_COLORS; i++) {
        if (counts[i] > 0) {
            used++;
        }
    }
    return used;
}

void drawFramedBox(int x, int y, int w, int h, Color fillColor, Color borderColor) {
    DrawRectangle(x, y, w, h, fillColor);
    DrawRectangleLines(x, y, w, h, borderColor);
}

void drawRightAlignedText(const std::string text, int rightX, int y, int fontSize, Color color) {
    int textWidth = MeasureText(text.c_str(), fontSize);
    DrawText(text.c_str(), rightX - textWidth, y, fontSize, color);
}

void drawHeaderBox(int x, int y, int w, int h,
                   const std::string title, const std::string theme,
                   Color boxFill, Color boxBorder, Color titleColor, Color accentColor) {
    drawFramedBox(x, y, w, h, boxFill, boxBorder);
    DrawRectangle(x, y, 6, h, accentColor);
    DrawText(title.c_str(), x + 22, y + 13, 28, titleColor);
    DrawText(theme.c_str(), x + 22, y + 46, 15, accentColor);
}

void drawPixelCanvasBox(int x, int y, int w, int h,
                        const int grid[GRID_ROWS][GRID_COLS],
                        Color boxFill, Color boxBorder, Color labelColor) {
    drawFramedBox(x, y, w, h, boxFill, boxBorder);

    std::string heading = "24x24 PIXEL ART CANVAS";
    int headingW = MeasureText(heading.c_str(), 15);
    DrawText(heading.c_str(), x + (w - headingW) / 2, y + 13, 15, labelColor);

    int gridStartX = x + CANVAS_PAD;
    int gridStartY = y + CANVAS_PAD + CANVAS_LABEL_H;
    int gridTotalSize = GRID_COLS * CELL_SIZE;

    Color cellBorder = {255, 255, 255, 34};
    Color frameBorder = {148, 163, 184, 255};

    for (int row = 0; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            int cellX = gridStartX + col * CELL_SIZE;
            int cellY = gridStartY + row * CELL_SIZE;
            Color cellColor = getColorFromCode(grid[row][col]);

            DrawRectangle(cellX, cellY, CELL_SIZE, CELL_SIZE, cellColor);
            DrawRectangleLines(cellX, cellY, CELL_SIZE, CELL_SIZE, cellBorder);
        }
    }

    DrawRectangleLines(gridStartX - 1, gridStartY - 1,
                       gridTotalSize + 2, gridTotalSize + 2, frameBorder);
}

void drawLegendAndStatsBox(int x, int y, int w, int h,
                           const std::string colorNames[NUM_COLORS],
                           const int colorCounts[NUM_COLORS],
                           int totalCells, int artworkPixels, int colorsUsed,
                           Color boxFill, Color boxBorder, Color titleColor,
                           Color textColor, Color accentColor, Color mutedColor) {
    drawFramedBox(x, y, w, h, boxFill, boxBorder);

    int padX = 20;
    int contentRight = x + w - padX;
    DrawText("COLOR LEGEND", x + padX, y + 15, 18, titleColor);
    drawRightAlignedText("PIXELS", contentRight, y + 18, 13, mutedColor);
    DrawLine(x + padX, y + 40, contentRight, y + 40, boxBorder);

    int rowStartY = y + 52;
    int rowStep = 31;
    int swatchSize = 21;
    Color swatchBorder = {203, 213, 225, 255};

    for (int i = 0; i < NUM_COLORS; i++) {
        int rowY = rowStartY + i * rowStep;
        Color swatchColor = getColorFromCode(i);

        DrawRectangle(x + padX, rowY, swatchSize, swatchSize, swatchColor);
        DrawRectangleLines(x + padX, rowY, swatchSize, swatchSize, swatchBorder);

        std::string label = std::to_string(i) + " - " + colorNames[i];
        DrawText(label.c_str(), x + padX + swatchSize + 14, rowY + 3, 16, textColor);

        std::string countText = std::to_string(colorCounts[i]) + " px";
        drawRightAlignedText(countText, contentRight, rowY + 3, 16, accentColor);
    }

    int dividerY = y + 368;
    DrawLine(x + padX, dividerY, contentRight, dividerY, boxBorder);

    DrawText("SUMMARY STATS", x + padX, dividerY + 12, 13, mutedColor);

    std::string totalCellsStr = std::to_string(totalCells) + " (24x24)";
    std::string artworkStr = std::to_string(artworkPixels) + " px";
    std::string colorsUsedStr = std::to_string(colorsUsed) + " (Codes 0-9)";

    int statY = dividerY + 34;
    DrawText("Total Grid Cells:", x + padX, statY, 15, textColor);
    drawRightAlignedText(totalCellsStr, contentRight, statY, 15, titleColor);

    DrawText("Artwork Pixels (1-9):", x + padX, statY + 25, 15, textColor);
    drawRightAlignedText(artworkStr, contentRight, statY + 25, 15, titleColor);

    DrawText("Colors Used:", x + padX, statY + 50, 15, textColor);
    drawRightAlignedText(colorsUsedStr, contentRight, statY + 50, 15, accentColor);
}

void drawFooterBox(int x, int y, int w, int h,
                   const std::string studentName, const std::string rollNo,
                   const std::string section, const std::string cardLabel,
                   Color boxFill, Color boxBorder, Color textColor, Color accentColor) {
    drawFramedBox(x, y, w, h, boxFill, boxBorder);

    std::string studentInfo = "Student: " + studentName +
                              "   |   Roll No: " + rollNo +
                              "   |   Section: " + section;
    DrawText(studentInfo.c_str(), x + 18, y + 13, 16, textColor);
    drawRightAlignedText(cardLabel, x + w - 18, y + 13, 16, accentColor);
}

int main(){
    const std::string artworkTitle = "LIGHTHOUSE AT NIGHT";
    const std::string artworkTheme = "Theme: Coastal Night Gallery  (24x24 Color-by-Number)";

    const std::string studentName = "Hania Khalid";
    const std::string rollNumber = "260201077";
    const std::string section = "CS_07(B)";
    const std::string cardLabel = "Card #01";

    const std::string colorNames[NUM_COLORS] = {
        "Midnight Sky",
        "Starlight Yellow",
        "Beam Gold",
        "Tower White",
        "Signal Red",
        "Slate Stone",
        "Basalt Cliff",
        "Deep Ocean",
        "Wave Cyan",
        "Warm Ember"
    };

    const int pixelGrid[GRID_ROWS][GRID_COLS] = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,1,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0},
        {0,1,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0},
        {0,1,1,0,0,0,0,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,1,0,0,0,0,0,4,4,4,0,0,0,0,0,0,0,0,0,0,0,2,2},
        {0,0,1,1,0,0,0,4,4,4,4,4,0,0,0,0,0,2,2,2,2,2,2,2},
        {0,0,0,0,0,0,4,4,4,4,4,4,4,0,2,2,2,2,1,1,1,1,1,1},
        {0,0,0,0,0,0,5,2,1,1,1,2,5,2,1,1,1,1,1,1,1,1,1,1},
        {0,0,0,0,0,5,5,2,1,1,1,2,5,1,1,1,1,1,1,1,1,1,1,1},
        {0,1,0,0,0,5,5,5,5,5,5,5,5,2,2,2,2,1,1,1,1,1,2,2},
        {0,0,0,0,0,0,6,5,5,5,5,5,6,0,0,0,2,2,2,2,2,2,2,2},
        {0,0,0,0,0,0,0,3,3,3,3,3,0,0,0,0,0,0,0,0,2,2,2,2},
        {0,0,0,0,0,0,0,3,3,9,3,3,0,0,0,0,0,1,0,0,0,0,0,0},
        {0,0,0,1,0,0,0,4,4,4,4,4,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,4,4,4,4,4,0,0,0,0,0,0,0,0,0,1,0,0},
        {0,0,0,0,0,0,3,3,3,3,3,3,3,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,3,3,3,9,3,3,3,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,4,4,4,4,4,4,4,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,4,4,6,9,6,4,4,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,5,5,5,6,9,6,5,5,5,0,0,0,0,0,0,0,0,0,0},
        {7,7,7,3,5,5,6,6,6,6,6,6,6,5,5,3,7,7,7,7,7,7,7,7},
        {8,8,7,5,6,6,6,6,6,6,6,6,6,6,6,5,8,8,7,7,2,2,2,7},
        {7,7,8,8,7,7,7,3,8,8,7,7,7,8,8,7,7,7,1,1,1,1,2,7},
        {7,7,7,7,7,8,8,7,7,7,7,8,8,7,7,7,7,7,8,8,2,2,7,8}
    };

    int colorCounts[NUM_COLORS];
    countPixels(pixelGrid, colorCounts);
    int totalCells = GRID_ROWS * GRID_COLS;
    int artworkPixels = countArtworkPixels(colorCounts);
    int colorsUsed = countColorsUsed(colorCounts);

    const int outerX = OUTER_MARGIN;
    const int outerY = OUTER_MARGIN;
    const int outerW = WINDOW_WIDTH - 2 * OUTER_MARGIN;
    const int outerH = WINDOW_HEIGHT - 2 * OUTER_MARGIN;

    const int contentX = outerX + INNER_PAD;
    const int contentY = outerY + INNER_PAD;
    const int contentW = outerW - 2 * INNER_PAD;

    const int headerX = contentX;
    const int headerY = contentY;
    const int headerW = contentW;
    const int headerH = HEADER_HEIGHT;

    const int middleY = headerY + headerH + BOX_GAP;
    const int canvasW = GRID_COLS * CELL_SIZE + 2 * CANVAS_PAD;
    const int canvasH = GRID_ROWS * CELL_SIZE + 2 * CANVAS_PAD + CANVAS_LABEL_H;
    const int canvasX = contentX;

    const int legendX = canvasX + canvasW + BOX_GAP;
    const int legendW = contentW - canvasW - BOX_GAP;
    const int legendH = canvasH;

    const int footerX = contentX;
    const int footerY = middleY + canvasH + BOX_GAP;
    const int footerW = contentW;
    const int footerH = FOOTER_HEIGHT;

    const Color windowBg = {7, 11, 20, 255};
    const Color outerFill = {13, 21, 38, 255};
    const Color outerBorder = {56, 189, 248, 255};
    const Color boxFill = {17, 28, 51, 255};
    const Color boxBorder = {71, 85, 105, 255};
    const Color titleColor = {241, 245, 249, 255};
    const Color textColor = {226, 232, 240, 255};
    const Color accentColor = {56, 189, 248, 255};
    const Color mutedColor = {148, 163, 184, 255};

    std::string windowTitle = "Pixel Art Gallery Card - " + artworkTitle + " (" + rollNumber + ")";
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, windowTitle.c_str());
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_S)) {
            TakeScreenshot("output.png");
        }

        BeginDrawing();
        ClearBackground(windowBg);

        drawFramedBox(outerX, outerY, outerW, outerH, outerFill, outerBorder);

        drawHeaderBox(headerX, headerY, headerW, headerH,
                      artworkTitle, artworkTheme,
                      boxFill, boxBorder, titleColor, accentColor);

        drawPixelCanvasBox(canvasX, middleY, canvasW, canvasH,
                           pixelGrid, boxFill, boxBorder, titleColor);

        drawLegendAndStatsBox(legendX, middleY, legendW, legendH,
                              colorNames, colorCounts,
                              totalCells, artworkPixels, colorsUsed,
                              boxFill, boxBorder, titleColor,
                              textColor, accentColor, mutedColor);
                              
        drawFooterBox(footerX, footerY, footerW, footerH,
                      studentName, rollNumber, section, cardLabel,
                      boxFill, boxBorder, textColor, accentColor);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
