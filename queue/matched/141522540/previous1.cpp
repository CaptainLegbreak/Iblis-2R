// a custom protobuf parser: unknowns go to a CodedOutput text stream (drafted by work/pbcgen.py)
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x000000014071FC60
bool sub_0000000141521930(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x0000000141521930
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
void* sub_0000000141523C30(RepeatedPtrField_14015C740* pField);   // 0x0000000141523C30

// the string output stream's function table
extern const void* const g_00000001417708F0[];   // 0x00000001417708F0

typedef bool (*OutputNext_1413D2BF0)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_1413D2BF0)(void* pStream, int nCount);

struct StringOutput_1413D2BF0
{
    const void* const* pVtbl;
    void* pTarget;
};

struct CodedOutput_1413D2BF0
{
    StringOutput_1413D2BF0* pOutput;    // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10
    int nTotalBytes;                    // 0x14
    bool bHadError;                     // 0x18
    bool bAliasing;                     // 0x19

    CodedOutput_1413D2BF0() {}
    ~CodedOutput_1413D2BF0()
    {
        if (nBufferSize > 0)
            ((OutputBackUp_1413D2BF0)pOutput->pVtbl[2])(pOutput, nBufferSize);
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

struct Msg_0000000141521930
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_0000000141521930(this, input);
    }
};

struct Message_141522540
{
    const void* pVtbl;
    void* pMetadata;
    char pad10[0x20];
    unsigned int _has_bits_[1];
    int _cached_size_;
    ::google::protobuf::string* field10_;
    ::google::protobuf::string* field20_;
    ::google::protobuf::uint64 field30_;
    ::google::protobuf::string* field50_;
    ::google::protobuf::string* field60_;
    ::google::protobuf::int32 field40_;
    ::google::protobuf::int32 field110_;
    ::google::protobuf::string* field70_;
    ::google::protobuf::string* field130_;
    RepeatedPtrField_14015C740 field140_;
    ::google::protobuf::string* field150_;
    inline void set_has_field10() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field20() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field30() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field40() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field50() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field60() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field70() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field110() { _has_bits_[0] |= 0x00000080u; }
    inline void set_has_field130() { _has_bits_[0] |= 0x00000100u; }
    inline void set_has_field150() { _has_bits_[0] |= 0x00000400u; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline ::google::protobuf::string* mutable_field10() {
      set_has_field10();
      if (field10_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field10_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field10_;
    }
    inline const ::google::protobuf::string& field20() const { return *field20_; }
    inline ::google::protobuf::string* mutable_field20() {
      set_has_field20();
      if (field20_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field20_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field20_;
    }
    inline const ::google::protobuf::string& field50() const { return *field50_; }
    inline ::google::protobuf::string* mutable_field50() {
      set_has_field50();
      if (field50_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field50_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field50_;
    }
    inline const ::google::protobuf::string& field60() const { return *field60_; }
    inline ::google::protobuf::string* mutable_field60() {
      set_has_field60();
      if (field60_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field60_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field60_;
    }
    inline const ::google::protobuf::string& field70() const { return *field70_; }
    inline ::google::protobuf::string* mutable_field70() {
      set_has_field70();
      if (field70_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field70_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field70_;
    }
    inline const ::google::protobuf::string& field130() const { return *field130_; }
    inline ::google::protobuf::string* mutable_field130() {
      set_has_field130();
      if (field130_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field130_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field130_;
    }
    inline Msg_0000000141521930* add_field140() { return reinterpret_cast<Msg_0000000141521930*>(sub_0000000141523C30(&field140_)); }
    inline const ::google::protobuf::string& field150() const { return *field150_; }
    inline ::google::protobuf::string* mutable_field150() {
      set_has_field150();
      if (field150_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field150_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field150_;
    }
};
// 0x0000000141522540
bool sub_0000000141522540(Message_141522540* pThis, ::google::protobuf::io::CodedInputStream* input)
{
    StringOutput_1413D2BF0 tUnknownString;
    tUnknownString.pVtbl = g_00000001417708F0;
    tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_1413D2BF0 tUnknown;
    void* pData;
    tUnknown.pOutput = &tUnknownString;
    tUnknown.pBuffer = nullptr;
    tUnknown.nBufferSize = 0;
    tUnknown.nTotalBytes = 0;
    tUnknown.bHadError = false;
    tUnknown.bAliasing = false;
    {
        OutputNext_1413D2BF0 pfNext = (OutputNext_1413D2BF0)tUnknown.pOutput->pVtbl[1];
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
      // optional string field10 = 10;
      case 10: {
        if (tag == 82) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field10()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(162)) goto parse_field20;
        break;
      }

      // optional string field20 = 20;
      case 20: {
        if (tag == 162) {
         parse_field20:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field20()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(240)) goto parse_field30;
        break;
      }

      // optional uint64 field30 = 30;
      case 30: {
        if (tag == 240) {
         parse_field30:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field30_)));
          pThis->set_has_field30();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(320)) goto parse_field40;
        break;
      }

      // optional int32 field40 = 40;
      case 40: {
        if (tag == 320) {
         parse_field40:
          DO_((sub_000000014071FC60(input, &pThis->field40_)));
          pThis->set_has_field40();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(402)) goto parse_field50;
        break;
      }

      // optional string field50 = 50;
      case 50: {
        if (tag == 402) {
         parse_field50:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field50()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(482)) goto parse_field60;
        break;
      }

      // optional string field60 = 60;
      case 60: {
        if (tag == 482) {
         parse_field60:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field60()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(562)) goto parse_field70;
        break;
      }

      // optional string field70 = 70;
      case 70: {
        if (tag == 562) {
         parse_field70:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field70()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(880)) goto parse_field110;
        break;
      }

      // optional int32 field110 = 110;
      case 110: {
        if (tag == 880) {
         parse_field110:
          DO_((sub_000000014071FC60(input, &pThis->field110_)));
          pThis->set_has_field110();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(1042)) goto parse_field130;
        break;
      }

      // optional string field130 = 130;
      case 130: {
        if (tag == 1042) {
         parse_field130:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field130()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(1122)) goto parse_field140;
        break;
      }

      // repeated Msg_0000000141521930 field140 = 140;
      case 140: {
        if (tag == 1122) {
         parse_field140:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->add_field140()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(1122)) goto parse_field140;
        if (input->ExpectTag(1202)) goto parse_field150;
        break;
      }

      // optional string field150 = 150;
      case 150: {
        if (tag == 1202) {
         parse_field150:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field150()));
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
