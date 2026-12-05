#include "ResumeStore.h"

#include <Arduino.h>
#include <LittleFS.h>

namespace resume_store {

namespace {
    const char* FILE_PATH = "/resume.bin";
    const char* TEMP_PATH = "/resume.tmp";

    bool mounted = false;
}

bool begin(){
    mounted = LittleFS.begin(true, "/littlefs", 4, "spiffs");
    if(!mounted){ Serial.println("Resume: no file system, a cook won't carry on after a restart"); }
    return mounted;
}

bool save(const resume::Snapshot& snapshot){
    if(!mounted){ return false; }
    // Written in pieces, straight from the snapshot: an encoded copy would take another 5.9 KB of RAM
    uint8_t  header[resume::HEADER_SIZE];
    resume::write_header(header);
    uint32_t crc = resume::checksum(header, snapshot);

    File file = LittleFS.open(TEMP_PATH, "w");
    if(!file){ return false; }
    size_t written = file.write(header, sizeof(header));
    written += file.write(reinterpret_cast<const uint8_t*>(&snapshot), sizeof(snapshot));
    written += file.write(reinterpret_cast<const uint8_t*>(&crc), sizeof(crc));
    file.close();
    if(written != resume::encoded_size()){
        LittleFS.remove(TEMP_PATH);
        return false;
    }
    LittleFS.remove(FILE_PATH);     // LittleFS.rename() won't replace an existing file
    return LittleFS.rename(TEMP_PATH, FILE_PATH);
}

bool load(resume::Snapshot& snapshot){
    if(!mounted){ return false; }
    // A save that lost power between the remove and the rename left only the temporary file
    if(!LittleFS.exists(FILE_PATH) && LittleFS.exists(TEMP_PATH)){ LittleFS.rename(TEMP_PATH, FILE_PATH); }
    if(!LittleFS.exists(FILE_PATH)){ return false; }

    File file = LittleFS.open(FILE_PATH, "r");
    if(!file){ return false; }
    // Read straight into the snapshot, cleared again on a refusal
    uint8_t  header[resume::HEADER_SIZE];
    uint32_t crc = 0;
    bool whole = file.size() == resume::encoded_size()
              && file.read(header, sizeof(header)) == sizeof(header)
              && file.read(reinterpret_cast<uint8_t*>(&snapshot), sizeof(snapshot)) == sizeof(snapshot)
              && file.read(reinterpret_cast<uint8_t*>(&crc), sizeof(crc)) == sizeof(crc);
    file.close();
    if(whole && resume::check(header, snapshot, crc)){ return true; }
    memset(&snapshot, 0, sizeof(snapshot));     // not half a file in the snapshot the saves reuse

    Serial.println("Resume: the saved cook is unreadable or of another version, removed");
    LittleFS.remove(FILE_PATH);
    return false;
}

void erase(){
    if(!mounted){ return; }
    LittleFS.remove(FILE_PATH);
    LittleFS.remove(TEMP_PATH);
}

}  // namespace resume_store
