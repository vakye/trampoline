
#include "tr.h"

typedef struct
{
    tr_str Text;
    tr_b32 Checked;
} todo_entry;

static todo_entry TodoEntries[512] = {0};
static tr_u32 TodoEntryCount = 0;

static tr_usize ParseTodoEntryFromString(tr_str String, tr_usize Index)
{
    if (Index >= String.Size)
        return (String.Size);

    tr_str Slice = trViewString(String, Index, String.Size - Index);

    tr_b32 Checked = TR_FALSE;

    if (trStringStartsWith(Slice, trStr("[ ] ")))
    {
        Checked = TR_FALSE;
        Index += 4;
    }
    else if (trStringStartsWith(Slice, trStr("[x] ")))
    {
        Checked = TR_TRUE;
        Index += 4;
    }
    else
    {
        return TR_MIN(String.Size, Index + 1);
    }

    tr_usize TextBeginIndex = Index;
    tr_usize TextEndIndex = Index;

    while (Index < String.Size)
    {
        if (String.Data[Index] == '\n')
        {
            TextEndIndex = Index;
            Index += 1;
            break;
        }

        Index += 1;
    }

    tr_str Text = trViewString(String, TextBeginIndex, TextEndIndex - TextBeginIndex);

    TR_ASSERT(TodoEntryCount <= TR_ARRAY_COUNT(TodoEntries));

    todo_entry* Entry = TodoEntries + TodoEntryCount++;

    Entry->Checked = Checked;
    Entry->Text = Text;

    return (Index);
}

void Setup(void)
{
    tr_str TodoString = trStr(
        "[x] Write example_todo.c\n"
        "[x] Design file format for storing entires in example_todo.c\n"
        "[x] Click to toggle checkbox in example_todo.c\n"
        "[ ] Drag to reorganize tasks in example_todo.c\n"
        "[ ] Implement feature to create/delete/update todo entries in example_todo.c\n"
    );

    tr_usize Index = 0;

    while (Index < TodoString.Size)
    {
        Index = ParseTodoEntryFromString(TodoString, Index);
    }
}

void Frame(tr_f32 LastFrameTime)
{
    trSetClearColor(0.0f, 0.0f, 0.0f, 0.75f);

    static tr_u32 PressingEntryIndex = ~0u;
    tr_u32 HoveringEntryIndex = PressingEntryIndex;

    tr_b32 MouseLeftPressed = TR_FALSE;
    tr_b32 MouseLeftReleased = TR_FALSE;

    tr_f32 MouseX = trGetMouseX();
    tr_f32 MouseY = trGetMouseY();

    tr_u32 EventCount = trGetEventCount();

    for (tr_u32 Index = 0; Index < EventCount; Index++)
    {
        tr_event Event = trGetEvent(Index);

        switch (Event.Kind)
        {
            default: break;

            case TR_EVENT_KIND_MOUSE_BUTTON:
            {
                tr_mouse_button Button = Event.MouseButton.Button;
                tr_b32 IsDown = Event.MouseButton.IsDown;

                MouseLeftPressed = IsDown;
                MouseLeftReleased = !IsDown;
            } break;
        }
    }

    if ((MouseLeftReleased) && (PressingEntryIndex != ~0u))
    {
        todo_entry* Entry = TodoEntries + PressingEntryIndex;

        Entry->Checked = !Entry->Checked;

        PressingEntryIndex = ~0u;
        HoveringEntryIndex = ~0u;
    }

    tr_f32 MarginX = 20;
    tr_f32 MarginY = 20;

    tr_f32 PadX = 12;
    tr_f32 PadY = 12;

    tr_f32 BoundMinX = MarginX;
    tr_f32 BoundMinY = MarginY;
    tr_f32 BoundMaxX = trGetWindowWidth() - MarginX;
    tr_f32 BoundMaxY = trGetWindowHeight() - MarginY;

    tr_f32 X = BoundMinX;
    tr_f32 Y = BoundMinY;

    for (tr_u32 Index = 0; Index < TodoEntryCount; Index++)
    {
        todo_entry* Entry = TodoEntries + Index;

        tr_str Text = Entry->Text;

        tr_f32 CheckboxSizeY = trGetTextLineHeight() * 0.65f;
        tr_f32 CheckboxSizeX = CheckboxSizeY;

        tr_f32 ContentAreaSizeX = (BoundMaxX - BoundMinX) - 2*MarginX;
        tr_f32 ContentAreaSizeY = trGetTextLineHeight();

        {
            tr_f32 OffsetX = CheckboxSizeX + 2*PadX;

            for (tr_usize Index = 0; Index < Text.Size; Index++)
            {
                char Character = Text.Data[Index];

                if ((Character >= 32) && (Character <= 126))
                {
                    OffsetX += trGetGlyphAdvance(Character);
                }
                else if (Character == '\t')
                {
                    OffsetX += 4 * trGetGlyphAdvance(' ');
                }
                else if (Character == '\n')
                {
                    OffsetX = 0.0f;
                    ContentAreaSizeY += trGetTextLineHeight();
                }

                if (OffsetX > ContentAreaSizeX)
                {
                    OffsetX = 0.0f;
                    ContentAreaSizeY += trGetTextLineHeight();
                }
            }
        }

        tr_f32 BoxSizeX = ContentAreaSizeX + 2*MarginX;
        tr_f32 BoxSizeY = ContentAreaSizeY + 2*MarginY;

        trRect2D(
            X,
            Y,
            X + BoxSizeX,
            Y + BoxSizeY,
            0.12f, 0.14f, 0.16f, 0.8f
        );

        tr_f32 CheckboxX = X + MarginX;
        tr_f32 CheckboxY = Y + trGetTextLineHeight() * 0.85f;

        tr_f32 Apron = 10.0f;

        tr_f32 HoverRegionMinX = CheckboxX - Apron;
        tr_f32 HoverRegionMinY = CheckboxY - Apron;
        tr_f32 HoverRegionMaxX = CheckboxX + CheckboxSizeX + Apron;
        tr_f32 HoverRegionMaxY = CheckboxY + CheckboxSizeY + Apron;

        tr_b32 IsHovering =
            (HoverRegionMinX < MouseX) &&
            (HoverRegionMinY < MouseY) &&
            (HoverRegionMaxX > MouseX) &&
            (HoverRegionMaxY > MouseY);

        if ((PressingEntryIndex == ~0u) && (IsHovering))
        {
            HoveringEntryIndex = Index;
        }

        if ((MouseLeftPressed) && (HoveringEntryIndex == Index))
        {
            PressingEntryIndex = Index;
        }

        if ((HoveringEntryIndex == Index) || (PressingEntryIndex == Index))
        {
            tr_f32 Alpha = 0.2f;

            if (PressingEntryIndex == Index)
                Alpha += 0.2f;

            trRect2D(
                HoverRegionMinX,
                HoverRegionMinY,
                HoverRegionMaxX,
                HoverRegionMaxY,
                0.9f, 0.9f, 0.9f, Alpha
            );
        }

        if (Entry->Checked)
        {
            trRectOutline2D(
                CheckboxX,
                CheckboxY,
                CheckboxX + CheckboxSizeX,
                CheckboxY + CheckboxSizeY,
                2.0f,
                0.7f, 0.9f, 0.8f, 1.0f
            );

            tr_f32 InnerPadX = CheckboxSizeX * 0.3f;
            tr_f32 InnerPadY = CheckboxSizeY * 0.3f;

            trRect2D(
                CheckboxX + InnerPadX,
                CheckboxY + InnerPadY,
                CheckboxX + CheckboxSizeX - InnerPadX,
                CheckboxY + CheckboxSizeY - InnerPadY,
                0.7f, 0.9f, 0.8f, 1.0f
            );
        }
        else
        {
            trRectOutline2D(
                CheckboxX,
                CheckboxY,
                CheckboxX + CheckboxSizeX,
                CheckboxY + CheckboxSizeY,
                2.0f,
                0.9f, 0.4f, 0.5f, 1.0f
            );
        }

        tr_f32 TextX = CheckboxX + CheckboxSizeX + 2*PadX;
        tr_f32 TextY = Y + 0.5f*(BoxSizeY - ContentAreaSizeY);

        tr_f32 OffsetX = 0.0f;

        tr_usize LineBeginIndex = 0;
        tr_usize Index = 0;

        for (; Index < Text.Size; Index++)
        {
            char Character = Text.Data[Index];

            tr_f32 MaxOffsetX = ContentAreaSizeX - (TextX - CheckboxX);

            if ((Character >= 32) && (Character <= 126))
            {
                OffsetX += trGetGlyphAdvance(Character);
            }
            else if (Character == '\t')
            {
                OffsetX += 4 * trGetGlyphAdvance(' ');
            }
            else if (Character == '\n')
            {
                OffsetX = 0.0f;

                tr_usize From = LineBeginIndex;
                tr_usize Size = Index - From;

                trText2D(
                    trViewString(Text, From, Size),
                    TextX, TextY,
                    0.9f, 0.9f, 0.9f, 1.0f
                );

                TextX = CheckboxX;
                TextY += trGetTextLineHeight();

                LineBeginIndex = Index + 1;
            }

            if (OffsetX > MaxOffsetX)
            {
                OffsetX = 0.0f;

                tr_usize From = LineBeginIndex;
                tr_usize Size = Index - From;

                trText2D(
                    trViewString(Text, From, Size),
                    TextX, TextY,
                    0.9f, 0.9f, 0.9f, 1.0f
                );

                TextX = CheckboxX;
                TextY += trGetTextLineHeight();

                LineBeginIndex = Index;
            }
        }

        tr_usize From = LineBeginIndex;
        tr_usize Size = Index - From;

        trText2D(
            trViewString(Text, From, Size),
            TextX, TextY,
            0.9f, 0.9f, 0.9f, 1.0f
        );

        Y += BoxSizeY + PadY;
    }
}

#include "tr.c"

