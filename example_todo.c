
#include "tr.h"

typedef struct
{
    tr_str Text;
    tr_b32 Checked;
} todo_entry;

static todo_entry TodoEntries[] =
{
    {trStaticStr("Write example_todo.c"), TR_TRUE},
    {trStaticStr("Meeting for Exploring Computer Science project"), TR_FALSE},
    {trStaticStr("Meeting for Exploring Computer Science project. The quick brown fox jumps over the lazy dog."), TR_FALSE},
};

void Setup(void)
{
}

void Frame(tr_f32 LastFrameTime)
{
    trSetClearColor(0.0f, 0.0f, 0.0f, 0.75f);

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

    tr_usize TodoEntryCount = TR_ARRAY_COUNT(TodoEntries);

    for (tr_usize Index = 0; Index < TodoEntryCount; Index++)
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

