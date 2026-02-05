/*
 * Window Test - A small tool to open a window with a close button (AmigaOS 4)
 * Uses ReAction GUI toolkit.
 */

#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/dos.h>
#include <proto/window.h>
#include <proto/layout.h>
#include <proto/button.h>

#include <classes/window.h>
#include <gadgets/layout.h>
#include <gadgets/button.h>
#include <reaction/reaction_macros.h>

struct Library *WindowBase = NULL;
struct WindowIFace *IWindow = NULL;

struct Library *LayoutBase = NULL;
struct LayoutIFace *ILayout = NULL;

struct Library *ButtonBase = NULL;
struct ButtonIFace *IButton = NULL;

// Object ID
#define BID_CLOSE 1

void CleanUp(void) {
    if (IButton) IExec->DropInterface((struct Interface *)IButton);
    if (ButtonBase) IExec->CloseLibrary(ButtonBase);

    if (ILayout) IExec->DropInterface((struct Interface *)ILayout);
    if (LayoutBase) IExec->CloseLibrary(LayoutBase);

    if (IWindow) IExec->DropInterface((struct Interface *)IWindow);
    if (WindowBase) IExec->CloseLibrary(WindowBase);
}

int main(void) {
    // Open Classes
    // "window.class" acts as a library for the class pointers
    WindowBase = IExec->OpenLibrary("window.class", 51);
    if (WindowBase) {
        IWindow = (struct WindowIFace *)IExec->GetInterface(WindowBase, "main", 1, NULL);
    }

    LayoutBase = IExec->OpenLibrary("gadgets/layout.gadget", 51);
    if (LayoutBase) {
        ILayout = (struct LayoutIFace *)IExec->GetInterface(LayoutBase, "main", 1, NULL);
    }

    ButtonBase = IExec->OpenLibrary("gadgets/button.gadget", 51);
    if (ButtonBase) {
        IButton = (struct ButtonIFace *)IExec->GetInterface(ButtonBase, "main", 1, NULL);
    }

    if (!IWindow || !ILayout || !IButton) {
        IDOS->Printf("Failed to open required ReAction classes.\n");
        CleanUp();
        return 20;
    }

    // Create Window Object
    Object *winObj = WindowObject,
        WA_Title,        "Window Test",
        WA_ScreenTitle,  "Window Test",
        WA_Activate,     TRUE,
        WA_DepthGadget,  TRUE,
        WA_DragBar,      TRUE,
        WA_CloseGadget,  TRUE,
        WA_SizeGadget,   TRUE,
        WINDOW_Position, WPOS_CENTERMOUSE,
        WINDOW_ParentGroup, VLayoutObject,
            LAYOUT_AddChild, ButtonObject,
                GA_ID,        BID_CLOSE,
                GA_Text,      "Close",
                GA_RelVerify, TRUE,
            End,
        End,
    End;

    if (winObj) {
        struct Window *win = (struct Window *)RA_OpenWindow(winObj);
        
        if (win) {
            uint32 sigMask = 0;
            // Get proper signal mask using GetAttr (IIntuition->GetAttr) if macro fails, but GetAttr generic is best
            IIntuition->GetAttr(WINDOW_SigMask, winObj, &sigMask);
            
            BOOL running = TRUE;
            while (running) {
                uint32 wait = IExec->Wait(sigMask | SIGBREAKF_CTRL_C);
                
                if (wait & SIGBREAKF_CTRL_C) {
                    running = FALSE;
                }
                
                if (wait & sigMask) {
                    uint32 result;
                    int16 code = 0;
                    
                    while ((result = RA_HandleInput(winObj, &code)) != WMHI_LASTMSG) {
                        switch (result & WMHI_CLASSMASK) {
                            case WMHI_CLOSEWINDOW:
                                running = FALSE;
                                break;
                                
                            case WMHI_GADGETUP:
                                if ((result & WMHI_GADGETMASK) == BID_CLOSE) {
                                    running = FALSE;
                                }
                                break;
                        }
                    }
                }
            }
        } else {
            IDOS->Printf("Failed to open window.\n");
        }
        
        IIntuition->DisposeObject(winObj);
    } else {
        IDOS->Printf("Failed to create window object.\n");
    }

    CleanUp();
    return 0;
}
