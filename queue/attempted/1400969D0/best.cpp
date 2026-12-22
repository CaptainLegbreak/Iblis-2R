// rapidjson 1.1 PrettyWriter::PrettyPrefix (prettywriter.h), with WriteIndent inlined.
#include "/home/claude/scripts/rj/writer.h"
using namespace rapidjson;
enum Type_140096D40 { kNullType = 0, kFalseType, kTrueType, kObjectType, kArrayType, kStringType, kNumberType };
enum PrettyFormatOptions { kFormatDefault = 0, kFormatSingleLineArray = 1 };
struct PrettyWriter_1400969D0
{
    struct Level {
        size_t_rj valueCount;
        bool inArray;
    };
    StringBuffer* os_;                               // 0x00
    internal::Stack<CrtAllocator> level_stack_;      // 0x08
    int maxDecimalPlaces_;                           // 0x38
    bool hasRoot_;                                   // 0x3C
    char indentChar_;                                // 0x40
    unsigned indentCharCount_;                       // 0x44
    PrettyFormatOptions formatOptions_;              // 0x48
    void PrettyPrefix(Type_140096D40 type);
    __forceinline void WriteIndent() {
        size_t_rj count = (level_stack_.GetSize() / sizeof(Level)) * indentCharCount_;
        PutN(*os_, static_cast<char>(indentChar_), count);
    }
};
// 0x00000001400969D0
void PrettyWriter_1400969D0::PrettyPrefix(Type_140096D40 type)
{
    (void)type;
    if (level_stack_.GetSize() != 0) { // this value is not at root
        Level* level = level_stack_.template Top<Level>();

        if (level->inArray) {
            if (level->valueCount > 0) {
                os_->Put(','); // add comma if it is not the first element in array
                if (formatOptions_ & kFormatSingleLineArray)
                    os_->Put(' ');
            }

            if (!(formatOptions_ & kFormatSingleLineArray)) {
                os_->Put('\n');
                WriteIndent();
            }
        }
        else {  // in object
            if (level->valueCount > 0) {
                if (level->valueCount % 2 == 0) {
                    os_->Put(',');
                    os_->Put('\n');
                }
                else {
                    os_->Put(':');
                    os_->Put(' ');
                }
            }
            else
                os_->Put('\n');

            if (level->valueCount % 2 == 0)
                WriteIndent();
        }
        level->valueCount++;
    }
    else {
        hasRoot_ = true;
    }
}
