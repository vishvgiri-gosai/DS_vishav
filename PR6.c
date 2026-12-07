
#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#define RADIUS 25
#define MAX_NODES 15

struct node
{
    int data;
    struct node *left;
    struct node *right;
    int x, y;
};

int count = 0;
int position = 0;

// Create a new node
struct node* createNode(int value)
{
    struct node *newNode;

    newNode = (struct node*)malloc(sizeof(struct node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    count++;

    return newNode;
}

// Sort values in ascending order
void sortValues(int arr[], int n)
{
    int i, j, temp;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Build Balanced BST
struct node* buildBalancedBST(int arr[], int start, int end)
{
    int mid;
    struct node *root;

    if (start > end)
        return NULL;

    mid = (start + end) / 2;

    root = createNode(arr[mid]);

    root->left = buildBalancedBST(arr, start, mid - 1);

    root->right = buildBalancedBST(arr, mid + 1, end);

    return root;
}

// Calculate height of BST
int height(struct node *root)
{
    int leftHeight, rightHeight;

    if (root == NULL)
        return 0;

    leftHeight = height(root->left);
    rightHeight = height(root->right);

    if (leftHeight > rightHeight)
        return leftHeight + 1;

    return rightHeight + 1;
}

// Assign positions using inorder traversal
void setPosition(struct node *root, int depth,
                 int width, int levelGap)
{
    if (root == NULL)
        return;

    setPosition(root->left, depth + 1, width, levelGap);

    root->x = 60 + position * 90;
    root->y = 60 + depth * levelGap;

    position++;

    setPosition(root->right, depth + 1, width, levelGap);
}

// Draw a filled circle
void drawCircle(SDL_Renderer *renderer,
                int x, int y, int radius)
{
    int dx, dy;

    for (dy = -radius; dy <= radius; dy++)
    {
        for (dx = -radius; dx <= radius; dx++)
        {
            if (dx * dx + dy * dy <= radius * radius)
            {
                SDL_RenderDrawPoint(renderer,
                                    x + dx, y + dy);
            }
        }
    }
}

// Draw node value
void drawText(SDL_Renderer *renderer,
              TTF_Font *font, int value,
              int x, int y)
{
    char str[20];

    sprintf(str, "%d", value);

    SDL_Color white = {255, 255, 255, 255};

    SDL_Surface *surface =
        TTF_RenderText_Blended(font, str, white);

    if (surface == NULL)
        return;

    SDL_Texture *texture =
        SDL_CreateTextureFromSurface(renderer, surface);

    if (texture != NULL)
    {
        SDL_Rect rect;

        rect.w = surface->w;
        rect.h = surface->h;
        rect.x = x - rect.w / 2;
        rect.y = y - rect.h / 2;

        SDL_RenderCopy(renderer, texture, NULL, &rect);

        SDL_DestroyTexture(texture);
    }

    SDL_FreeSurface(surface);
}

// Draw connecting lines
void drawLines(SDL_Renderer *renderer, struct node *root)
{
    if (root == NULL)
        return;

    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);

    if (root->left != NULL)
    {
        SDL_RenderDrawLine(renderer,
            root->x, root->y,
            root->left->x, root->left->y);
    }

    if (root->right != NULL)
    {
        SDL_RenderDrawLine(renderer,
            root->x, root->y,
            root->right->x, root->right->y);
    }

    drawLines(renderer, root->left);
    drawLines(renderer, root->right);
}

// Draw all nodes
void drawNodes(SDL_Renderer *renderer,
               TTF_Font *font, struct node *root)
{
    if (root == NULL)
        return;

    drawNodes(renderer, font, root->left);

    SDL_SetRenderDrawColor(renderer, 37, 99, 235, 255);

    drawCircle(renderer, root->x, root->y, RADIUS);

    drawText(renderer, font, root->data,
             root->x, root->y);

    drawNodes(renderer, font, root->right);
}

// Inorder traversal
void inorder(struct node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

// Free memory
void freeTree(struct node *root)
{
    if (root != NULL)
    {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main()
{
    struct node *root = NULL;

    int arr[MAX_NODES];
    int n, value, i;
    int h, width, winHeight;
    int levelGap = 110;

    printf("Enter number of nodes (1 to 15): ");
    scanf("%d", &n);

    if (n < 1 || n > MAX_NODES)
    {
        printf("Please enter nodes between 1 and 15.\n");
        return 0;
    }

    // Take input values
    for (i = 0; i < n; i++)
    {
        printf("Enter value: ");
        scanf("%d", &arr[i]);
    }

    // Sort values
    sortValues(arr, n);

    // Remove duplicate values
    int uniqueCount = 0;

    for (i = 0; i < n; i++)
    {
        if (i == 0 || arr[i] != arr[i - 1])
        {
            arr[uniqueCount] = arr[i];
            uniqueCount++;
        }
    }

    // Create Balanced BST
    root = buildBalancedBST(arr, 0, uniqueCount - 1);

    printf("\nInorder Traversal: ");
    inorder(root);
    printf("\n");

    h = height(root);

    width = 120 + uniqueCount * 90;
    winHeight = 120 + h * levelGap;

    position = 0;

    setPosition(root, 0, width, levelGap);

    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        printf("SDL Error: %s\n", SDL_GetError());
        freeTree(root);
        return 1;
    }

    // Initialize SDL TTF
    if (TTF_Init() < 0)
    {
        printf("TTF Error: %s\n", TTF_GetError());
        SDL_Quit();
        freeTree(root);
        return 1;
    }

    // Load font
    TTF_Font *font = TTF_OpenFont(
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        18);

    if (font == NULL)
    {
        printf("Font Error: %s\n", TTF_GetError());
        TTF_Quit();
        SDL_Quit();
        freeTree(root);
        return 1;
    }

    // Create window
    SDL_Window *window = SDL_CreateWindow(
        "Balanced Binary Search Tree",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        winHeight,
        SDL_WINDOW_SHOWN
    );

    if (window == NULL)
    {
        printf("Window Error: %s\n", SDL_GetError());
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_Quit();
        freeTree(root);
        return 1;
    }

    // Create software renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_SOFTWARE
    );

    if (renderer == NULL)
    {
        printf("Renderer Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_Quit();
        freeTree(root);
        return 1;
    }

    // Set white background
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // Draw tree
    drawLines(renderer, root);
    drawNodes(renderer, font, root);

    // Show output
    SDL_RenderPresent(renderer);

    printf("\nClose the graphics window to exit.\n");

    SDL_Event event;
    int running = 1;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = 0;
        }

        SDL_Delay(10);
    }

    // Release resources
    freeTree(root);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_CloseFont(font);

    TTF_Quit();
    SDL_Quit();

    return 0;
}