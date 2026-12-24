// a custom protobuf parser: unknowns go to a CodedOutput text stream (drafted by work/pbcgen.py)
#include <new>

#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#define inline __forceinline
#include "google/protobuf/io/coded_stream_ltcg.h"
#undef inline
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

struct Message_1414863B0;
struct CodedInputStream;
bool sub_00000001414863B0(Message_1414863B0* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x00000001414863B0
void* sub_00000001412B43E0(void* pThis);   // 0x00000001412B43E0
// iblis: differs called as the inlined mutable accessor in this parser (0x00000001412B43E0)
struct Message_141483D60;
bool sub_0000000141483D60(Message_141483D60* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x0000000141483D60
void* sub_00000001412B4450(void* pThis);   // 0x00000001412B4450
// iblis: differs called as the inlined mutable accessor in this parser (0x00000001412B4450)
struct Message_1413347A0;
bool sub_00000001413347A0(Message_1413347A0* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x00000001413347A0
void* sub_0000000141482DC0(void* pThis);   // 0x0000000141482DC0
// iblis: differs called as the inlined mutable accessor in this parser (0x0000000141482DC0)
bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250
class Message_1414876C0;
bool sub_000000014148BC30(::google::protobuf::io::CodedInputStream* input, Message_1414876C0* value);   // 0x000000014148BC30
struct Message_14148A140;
bool sub_000000014148A140(Message_14148A140* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x000000014148A140
void* sub_000000014145FA60(void* pThis);   // 0x000000014145FA60
// iblis: differs called as the inlined mutable accessor in this parser (0x000000014145FA60)
bool sub_0000000141344420(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x0000000141344420
// iblis: differs uses the header's CodedInputStream so the inline ReadMessageNoVirtual matches
void* sub_0000000141482F30(void* pThis);   // 0x0000000141482F30
// iblis: differs called as the inlined mutable accessor in this parser (0x0000000141482F30)

// the string output stream's function table
extern const void* const g_00000001416836C0[];   // 0x00000001416836C0

typedef bool (*OutputNext_141344420)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_141344420)(void* pStream, int nCount);

struct StringOutput_141344420
{
    const void* const* pVtbl;
    void* pTarget;
};

struct CodedOutput_141344420
{
    StringOutput_141344420* pOutput;    // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10
    int nTotalBytes;                    // 0x14
    bool bHadError;                     // 0x18
    bool bAliasing;                     // 0x19

    CodedOutput_141344420() {}
    ~CodedOutput_141344420()
    {
        if (nBufferSize > 0)
            ((OutputBackUp_141344420)pOutput->pVtbl[2])(pOutput, nBufferSize);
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

struct Msg_00000001414863B0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001414863B0((Message_1414863B0*)this, input);
    }
};

struct Msg_0000000141483D60
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_0000000141483D60((Message_141483D60*)this, input);
    }
};

struct Msg_00000001413347A0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001413347A0((Message_1413347A0*)this, input);
    }
};

struct Msg_000000014148A140
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_000000014148A140((Message_14148A140*)this, input);
    }
};

struct Msg_0000000141344420
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_0000000141344420(this, input);
    }
};

struct Message_141488660
{
    const void* pVtbl;
    void* pMetadata;
    char pad10[0x20];
    unsigned int _has_bits_[1];
    int _cached_size_;
    Msg_00000001414863B0* field1_;
    ::google::protobuf::uint64 field2_;
    ::google::protobuf::int64 field3_;
    Msg_0000000141483D60* field4_;
    Msg_00000001413347A0* field5_;
    ::google::protobuf::string* field6_;
    ::google::protobuf::uint64 field8_;
    ::google::protobuf::uint64 field9_;
    ::google::protobuf::string* field10_;
    Message_1414876C0* field20_;
    Message_1414876C0* field21_;
    Msg_000000014148A140* field1000_;
    Msg_0000000141344420* field1001_;
    ::google::protobuf::uint32 field7_;
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000080u; }
    inline void set_has_field9() { _has_bits_[0] |= 0x00000100u; }
    inline void set_has_field10() { _has_bits_[0] |= 0x00000200u; }
    inline Msg_00000001414863B0* mutable_field1() { return reinterpret_cast<Msg_00000001414863B0*>(sub_00000001412B43E0(this)); }
    inline Msg_0000000141483D60* mutable_field4() { return reinterpret_cast<Msg_0000000141483D60*>(sub_00000001412B4450(this)); }
    inline Msg_00000001413347A0* mutable_field5() { return reinterpret_cast<Msg_00000001413347A0*>(sub_0000000141482DC0(this)); }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline ::google::protobuf::string* mutable_field6() {
      set_has_field6();
      if (field6_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field6_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field6_;
    }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline ::google::protobuf::string* mutable_field10() {
      set_has_field10();
      if (field10_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field10_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field10_;
    }
    Message_1414876C0* mutable_field20();   // 0x0000000141482E30
    Message_1414876C0* mutable_field21();   // 0x0000000141482EB0
    inline Msg_000000014148A140* mutable_field1000() { return reinterpret_cast<Msg_000000014148A140*>(sub_000000014145FA60(this)); }
    inline Msg_0000000141344420* mutable_field1001() { return reinterpret_cast<Msg_0000000141344420*>(sub_0000000141482F30(this)); }
};
// 0x0000000141488660
bool sub_0000000141488660(Message_141488660* pThis, ::google::protobuf::io::CodedInputStream* input)
{
    StringOutput_141344420 tUnknownString;
    tUnknownString.pVtbl = g_00000001416836C0;
    tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_141344420 tUnknown;
    void* pData;
    tUnknown.pOutput = &tUnknownString;
    tUnknown.pBuffer = nullptr;
    tUnknown.nBufferSize = 0;
    tUnknown.nTotalBytes = 0;
    tUnknown.bHadError = false;
    tUnknown.bAliasing = false;
    {
        OutputNext_141344420 pfNext = (OutputNext_141344420)tUnknown.pOutput->pVtbl[1];
        if (pfNext(tUnknown.pOutput, &pData, &tUnknown.nBufferSize))
        {
            tUnknown.pBuffer = (unsigned char*)pData;
            tUnknown.nTotalBytes += tUnknown.nBufferSize;
        }
        else
        {
            tUnknown.pBuffer = nullptr;
            tUnknown.nBufferSize = 0;
        }
        tUnknown.bHadError = false;
    }
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Msg_00000001414863B0 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // optional uint64 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field2_)));
          pThis->set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional int64 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int64, ::google::protobuf::internal::WireFormatLite::TYPE_INT64>(
                 input, &pThis->field3_)));
          pThis->set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Msg_0000000141483D60 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // optional Msg_00000001413347A0 field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional string field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // optional uint32 field7 = 7;
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_((sub_00000001406A2250(input, &pThis->field7_)));
          pThis->set_has_field7();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_field8;
        break;
      }

      // optional uint64 field8 = 8;
      case 8: {
        if (tag == 64) {
         parse_field8:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field8_)));
          pThis->set_has_field8();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_field9;
        break;
      }

      // optional uint64 field9 = 9;
      case 9: {
        if (tag == 72) {
         parse_field9:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field9_)));
          pThis->set_has_field9();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // optional string field10 = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field10()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(162)) goto parse_field20;
        break;
      }

      // optional Message_1414876C0 field20 = 20;
      case 20: {
        if (tag == 162) {
         parse_field20:
          DO_(sub_000000014148BC30(input, pThis->mutable_field20()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(170)) goto parse_field21;
        break;
      }

      // optional Message_1414876C0 field21 = 21;
      case 21: {
        if (tag == 170) {
         parse_field21:
          DO_(sub_000000014148BC30(input, pThis->mutable_field21()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(8002)) goto parse_field1000;
        break;
      }

      // optional Msg_000000014148A140 field1000 = 1000;
      case 1000: {
        if (tag == 8002) {
         parse_field1000:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field1000()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(8010)) goto parse_field1001;
        break;
      }

      // optional Msg_0000000141344420 field1001 = 1001;
      case 1001: {
        if (tag == 8010) {
         parse_field1001:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field1001()));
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
