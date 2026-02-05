#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/window.h>
#include <proto/layout.h>
#include <proto/button.h>
#include <classes/window.h>
#include <gadgets/layout.h>
#include <gadgets/button.h>
#include <reaction/reaction_macros.h>
#include <dos/dos.h>

#include <stdlib.h>

// Gadget IDs
enum {
    GID_MAIN = 0,
    GID_CLOSE_BTN
};

int main(void) {
    Object *win_obj = NULL;
    struct Window *win = NULL;

    // Create the window object with a layout and a single button
    win_obj = WindowObject,
        WA_Title, "Window test",
        WA_ScreenTitle, "Window Test Tool",
        WA_Activate, TRUE,
        WA_DepthGadget, TRUE,
        WA_DragBar, TRUE,
        WA_CloseGadget, TRUE,
        WA_SizeGadget, TRUE,
        WINDOW_Position, WPOS_CENTERMOUSE,
        WINDOW_ParentGroup, LayoutObject,
            LAYOUT_Orientation, LAYOUT_ORIENT_VERT,
            LAYOUT_SpaceOuter, TRUE,
            LAYOUT_BevelStyle, BVS_GROUP,
            
            LAYOUT_AddChild, ButtonObject,
                GA_ID, GID_CLOSE_BTN,
                GA_Text, "_Close Window",
                GA_RelVerify, TRUE,
            ButtonEnd,
            
        LayoutEnd,
    WindowEnd;

    if (!win_obj) {
        return 20;
    }

    // Open the window
    if ((win = (struct Window *)RA_OpenWindow(win_obj))) {
        uint32 sigmask = 0, sigs = 0;
        uint32 result = 0;
        uint16 code = 0;
        BOOL running = TRUE;

        // Get the signal mask for the window
        IIntuition->GetAttr(WINDOW_SigMask, win_obj, &sigmask);

        // Event Loop
        while (running) {
            sigs = IExec->Wait(sigmask | SIGBREAKF_CTRL_C);

            if (sigs & SIGBREAKF_CTRL_C) {
                running = FALSE;
            }

            // Handle Intuition events
            while ((result = RA_HandleInput(win_obj, &code))) {
                switch (result & WMHI_CLASSMASK) {
                    case WMHI_CLOSEWINDOW:
                        running = FALSE;
                        break;
                        
                    case WMHI_GADGETUP:
                        switch (result & WMHI_GADGETMASK) {
                            case GID_CLOSE_BTN:
                                running = FALSE;
                                break;
                        }
                        break;
                }
            }
        }
    }

    // Clean up
    IIntuition->DisposeObject(win_obj);
    
    return 0;
}
