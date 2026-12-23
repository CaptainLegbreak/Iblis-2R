// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches this global.
struct IAllocator;
static IAllocator* g_pAllocator;   // 0x0000000141F2E780
// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (written from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
// the varint and limit functions of coded_stream.cc are inlined at every sub-message here
#define inline __forceinline
#include "google/protobuf/io/coded_stream_ltcg.h"
#undef inline
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
// the string output stream's function table
extern const void* const g_00000001417708F0[];   // 0x00000001417708F0

typedef bool (*OutputNext_1413D2BF0)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_1413D2BF0)(void* pStream, int nCount);

struct StringOutput_1413D2BF0
{
    const void* const* pVtbl;
    void* pTarget;
};

// The varint fallback (middleware), defined here as LTCG saw it: callers keep values in r8-r10 across it.
static __declspec(noinline) unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget)
{
    pTarget[0] = (unsigned char)(nValue | 0x80);
    if (nValue >= (1 << 7))
    {
        pTarget[1] = (unsigned char)((nValue >> 7) | 0x80);
        if (nValue >= (1 << 14))
        {
            pTarget[2] = (unsigned char)((nValue >> 14) | 0x80);
            if (nValue >= (1 << 21))
            {
                pTarget[3] = (unsigned char)((nValue >> 21) | 0x80);
                if (nValue >= (1 << 28))
                {
                    pTarget[4] = (unsigned char)(nValue >> 28);
                    return pTarget + 5;
                }
                pTarget[3] &= 0x7F;
                return pTarget + 4;
            }
            pTarget[2] &= 0x7F;
            return pTarget + 3;
        }
        pTarget[1] &= 0x7F;
        return pTarget + 2;
    }
    pTarget[0] &= 0x7F;
    return pTarget + 1;
}
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct CodedOutput_1413D2BF0
{
    StringOutput_1413D2BF0* pOutput;    // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10
    int nTotalBytes;                    // 0x14
    bool bHadError;                     // 0x18
    bool bAliasing;                     // 0x19

    CodedOutput_1413D2BF0(StringOutput_1413D2BF0* pStream)
        : pOutput(pStream), pBuffer(nullptr), nBufferSize(0), nTotalBytes(0), bHadError(false), bAliasing(false)
    {
        Refresh();
        bHadError = false;
    }
    ~CodedOutput_1413D2BF0()
    {
        if (nBufferSize > 0)
            ((OutputBackUp_1413D2BF0)pOutput->pVtbl[2])(pOutput, nBufferSize);
    }
    // CodedOutputStream::WriteVarint32
    __forceinline void WriteVarint32(unsigned int nValue)
    {
        if (nBufferSize >= 5)
        {
            unsigned char* pTarget = pBuffer;
            unsigned char* pEnd = sub_0000000140A6B9B0(nValue, pTarget);
            int nSize = (int)(pEnd - pTarget);
            pBuffer += nSize;
            nBufferSize -= nSize;
        }
        else
        {
            unsigned char aBytes[5];
            int nSize = 0;
            while (nValue > 0x7F)
            {
                aBytes[nSize++] = ((unsigned char)nValue & 0x7F) | 0x80;
                nValue >>= 7;
            }
            aBytes[nSize++] = (unsigned char)nValue & 0x7F;
            sub_0000000140A6B840(this, aBytes, nSize);
        }
    }
    void Refresh()
    {
        void* pData;
        OutputNext_1413D2BF0 pfNext = (OutputNext_1413D2BF0)pOutput->pVtbl[1];
        if (pfNext(pOutput, &pData, &nBufferSize))
        {
            pBuffer = (unsigned char*)pData;
            nTotalBytes += nBufferSize;
        }
        else
        {
            pBuffer = nullptr;
            nBufferSize = 0;
        }
    }
};

bool sub_0000000140A7C0B0(::google::protobuf::io::CodedInputStream* pInput, unsigned int nTag, CodedOutput_1413D2BF0* pUnknown);   // 0x0000000140A7C0B0

class Message_1413D2BF0;
bool sub_00000001413F6D60(::google::protobuf::io::CodedInputStream* input, Message_1413D2BF0* value);   // 0x00000001413F6D60
class Object_14151BF90;
struct Field_14133FB90 { Object_14151BF90** ppElements; int nSize, nAllocated, nCapacity; };
Object_14151BF90* sub_000000014133FB90(Field_14133FB90* p);   // 0x000000014133FB90
bool sub_0000000140A6C3F0(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint64* value);   // 0x0000000140A6C3F0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
static __forceinline bool ReadDouble(::google::protobuf::io::CodedInputStream* input, double* value)
{
    ::google::protobuf::uint64 temp;
    if (!sub_0000000140A6C3F0(input, &temp)) return false;
    *value = ::google::protobuf::internal::WireFormatLite::DecodeDouble(temp);
    return true;
}

struct Message_14151B3C0
{
    const void* pVtbl;                                      // 0x00
    void* pMetadata;                                        // 0x08
    char unk0x10[0x20];
    ::google::protobuf::uint32 _has_bits_[1];               // 0x30
    char unk0x34[0x4];
    ::google::protobuf::string* field1_;                    // 0x38
    ::google::protobuf::uint64 field2_;                     // 0x40
    double field4_;                                         // 0x48
    int field3_;                                            // 0x50
    ::google::protobuf::uint32 field6_;                     // 0x54
    Field_14133FB90 field5_;                                // 0x58

    inline ::google::protobuf::string* mutable_field1() {
      _has_bits_[0] |= 0x00000001u;
      if (field1_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field1_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field1_;
    }
};

// 0x000000014151B3C0
bool sub_000000014151B3C0(Message_14151B3C0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
    StringOutput_1413D2BF0 tUnknownString;
    tUnknownString.pVtbl = g_00000001417708F0;
    tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_1413D2BF0 tUnknown(&tUnknownString);
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional string field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // optional u64 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field2_)));
          pThis->_has_bits_[0] |= 0x00000002u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional enum field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          {
            int value;
            DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
            switch (value) {
              case 1:
              case 2:
              case 3:
              case 4:
                pThis->_has_bits_[0] |= 0x00000004u;
                pThis->field3_ = value;
                break;
              default:
                tUnknown.WriteVarint32(tag);
              tUnknown.WriteVarint32(value);
                break;
            }
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(33)) goto parse_field4;
        break;
      }

      // optional double field4 = 4;
      case 4: {
        if (tag == 33) {
         parse_field4:
          DO_(ReadDouble(input, &pThis->field4_));
          pThis->_has_bits_[0] |= 0x00000008u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // repeated message field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_00000001413F6D60(input, reinterpret_cast<Message_1413D2BF0*>(sub_000000014133FB90(&pThis->field5_))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional uint32 field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_(sub_0000000140711F50(input, &pThis->field6_));
          pThis->_has_bits_[0] |= 0x00000020u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(sub_0000000140A7C0B0(input, tag, &tUnknown));
        break;
      }
    }
  }
success:
  return true;
failure:
  return false;
#undef DO_
}
