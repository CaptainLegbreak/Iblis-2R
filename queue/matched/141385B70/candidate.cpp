// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches this global.
struct IAllocator;
static IAllocator* g_pAllocator;   // 0x0000000141E3F510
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
#include "google/protobuf/wire_format_lite_inl.h"
#undef inline
#include "google/protobuf/wire_format.h"

bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250
// the string output stream's function table
extern const void* const g_00000001416836C0[];   // 0x00000001416836C0

typedef bool (*OutputNext_141344420)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_141344420)(void* pStream, int nCount);

struct StringOutput_141344420
{
    const void* const* pVtbl;
    void* pTarget;
};

// The varint fallback (middleware), defined here as LTCG saw it: callers keep values in r8-r10 across it.
static __declspec(noinline) unsigned char* sub_00000001409F1CA0(unsigned int nValue, unsigned char* pTarget)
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
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct CodedOutput_141344420
{
    StringOutput_141344420* pOutput;    // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10
    int nTotalBytes;                    // 0x14
    bool bHadError;                     // 0x18
    bool bAliasing;                     // 0x19

    CodedOutput_141344420(StringOutput_141344420* pStream)
        : pOutput(pStream), pBuffer(nullptr), nBufferSize(0), nTotalBytes(0), bHadError(false), bAliasing(false)
    {
        Refresh();
        bHadError = false;
    }
    ~CodedOutput_141344420()
    {
        if (nBufferSize > 0)
            ((OutputBackUp_141344420)pOutput->pVtbl[2])(pOutput, nBufferSize);
    }
    // CodedOutputStream::WriteVarint32
    __forceinline void WriteVarint32(unsigned int nValue)
    {
        if (nBufferSize >= 5)
        {
            unsigned char* pTarget = pBuffer;
            unsigned char* pEnd = sub_00000001409F1CA0(nValue, pTarget);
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
            sub_00000001409F1B30(this, aBytes, nSize);
        }
    }
    void Refresh()
    {
        void* pData;
        OutputNext_141344420 pfNext = (OutputNext_141344420)pOutput->pVtbl[1];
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

bool sub_0000000140A023A0(::google::protobuf::io::CodedInputStream* pInput, unsigned int nTag, CodedOutput_141344420* pUnknown);   // 0x0000000140A023A0

struct Message_139F520;
struct Owner_139F520;
Message_139F520* sub_00000001413106C0(Owner_139F520* pThis);   // 0x00000001413106C0
struct ProtoString_14132B2C0;
struct Msg_0000000141310620 { ProtoString_14132B2C0* MutableStr(); };   // 0x0000000141310620
struct Message_141385040;
bool sub_0000000141385040(Message_141385040* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x0000000141385040
struct Message_141385040
{
    inline bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input) { return sub_0000000141385040(this, input); }
};

struct Message_141385B70
{
    const void* pVtbl;                                      // 0x00
    void* pMetadata;                                        // 0x08
    char unk0x10[0x20];
    ::google::protobuf::uint32 _has_bits_[1];               // 0x30
    char unk0x34[0xC];
    int field1_;                                            // 0x40
    ::google::protobuf::uint32 field3_;                     // 0x44
    ::google::protobuf::uint64 field5_;                     // 0x48
    ::google::protobuf::uint64 field9_;                     // 0x50
    ::google::protobuf::uint32 field4_;                     // 0x58
    int field12_;                                           // 0x5C
};

// 0x0000000141385B70
bool sub_0000000141385B70(Message_141385B70* pThis, ::google::protobuf::io::CodedInputStream* input)
{
    StringOutput_141344420 tUnknownString;
    tUnknownString.pVtbl = g_00000001416836C0;
    tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_141344420 tUnknown(&tUnknownString);
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional enum field1 = 1;
      case 1: {
        if (tag == 8) {
          {
            int value;
            DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
            switch (value) {
              case 1:
              case 2:
              case 3:
              case 5:
              case 6:
              case 7:
              case 8:
              case 9:
                pThis->_has_bits_[0] |= 0x00000001u;
                pThis->field1_ = value;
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
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional bytes field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, reinterpret_cast<::google::protobuf::string*>(reinterpret_cast<Msg_0000000141310620*>(pThis)->MutableStr())));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional uint32 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_(sub_00000001406A2250(input, &pThis->field3_));
          pThis->_has_bits_[0] |= 0x00000004u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // optional uint32 field4 = 4;
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_(sub_00000001406A2250(input, &pThis->field4_));
          pThis->_has_bits_[0] |= 0x00000008u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional u64 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field5_)));
          pThis->_has_bits_[0] |= 0x00000010u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_field9;
        break;
      }

      // optional u64 field9 = 9;
      case 9: {
        if (tag == 72) {
         parse_field9:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field9_)));
          pThis->_has_bits_[0] |= 0x00000020u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // optional message field11 = 11;
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, reinterpret_cast<Message_141385040*>(sub_00000001413106C0(reinterpret_cast<Owner_139F520*>(pThis)))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(96)) goto parse_field12;
        break;
      }

      // optional enum field12 = 12;
      case 12: {
        if (tag == 96) {
         parse_field12:
          {
            int value;
            DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
            switch (value) {
              case 1:
              case 2:
              case 3:
              case 5:
              case 6:
              case 7:
              case 8:
              case 9:
                pThis->_has_bits_[0] |= 0x00000080u;
                pThis->field12_ = value;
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
        DO_(sub_0000000140A023A0(input, tag, &tUnknown));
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
