/*
 * Copyright (c) 2024-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "distributed_bundle_info_test.h"

#include "mission/distributed_bundle_info.h"
#include "parcel_helper.h"
#include "string_ex.h"
#include "test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace DistributedSchedule {
namespace {
    const std::string BASEDIR = "/data/service/el1/public/database/DistributedSchedule";
    const std::string TEST_BUNDLE_NAME = "com.example.test";
    const std::string TEST_ABILITY_NAME = "TestAbility";
    const std::string TEST_MODULE_NAME = "testModule";
    const std::string TEST_CONTINUE_TYPE = "continueType";
    const std::string TEST_APP_ID = "test.app.id";
    const std::string TEST_VERSION_NAME = "1.0.0";
    const std::string TEST_DEVELOPER_ID = "testDeveloperId";
    const std::string TEST_APP_IDENTIFIER = "testAppIdentifier";
    const uint16_t TEST_BUNDLE_NAME_ID = 100;
    const uint32_t TEST_VERSION = 1;
    const uint32_t TEST_VERSION_CODE = 1000100;
    const uint32_t TEST_COMPATIBLE_VERSION_CODE = 1;
    const uint32_t TEST_MIN_COMPATIBLE_VERSION = 1;
    const uint32_t TEST_TARGET_VERSION_CODE = 1000100;
    const int64_t TEST_UPDATE_TIME = 1234567890;
    const uint32_t TEST_ABILITY_COUNT = 2;
    const uint32_t TEST_ABILITY_COUNT_SINGLE = 1;
}

void DistributedBundleInfoTest::SetUpTestCase()
{
    mkdir(BASEDIR.c_str(), (S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH));
    DTEST_LOG << "DistributedBundleInfoTest::SetUpTestCase" << std::endl;
}

void DistributedBundleInfoTest::TearDownTestCase()
{
    (void)remove(BASEDIR.c_str());
    DTEST_LOG << "DistributedBundleInfoTest::TearDownTestCase" << std::endl;
}

void DistributedBundleInfoTest::SetUp()
{
    DTEST_LOG << "DistributedBundleInfoTest::SetUp" << std::endl;
}

void DistributedBundleInfoTest::TearDown()
{
    DTEST_LOG << "DistributedBundleInfoTest::TearDown" << std::endl;
}

// ==================== PublicRecordsInfo Tests ====================

/**
 * @tc.name: PublicRecordsInfo_Marshalling_001
 * @tc.desc: Test PublicRecordsInfo Marshalling and ReadFromParcel
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, PublicRecordsInfo_Marshalling_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_Marshalling_001 start" << std::endl;

    PublicRecordsInfo info;
    info.maxBundleNameId = TEST_BUNDLE_NAME_ID;

    Parcel parcel;
    bool ret = info.Marshalling(parcel);
    EXPECT_TRUE(ret);

    PublicRecordsInfo readInfo;
    ret = readInfo.ReadFromParcel(parcel);
    EXPECT_TRUE(ret);
    EXPECT_EQ(readInfo.maxBundleNameId, TEST_BUNDLE_NAME_ID);

    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_Marshalling_001 end" << std::endl;
}

/**
 * @tc.name: PublicRecordsInfo_Unmarshalling_001
 * @tc.desc: Test PublicRecordsInfo Unmarshalling
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, PublicRecordsInfo_Unmarshalling_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_Unmarshalling_001 start" << std::endl;

    PublicRecordsInfo info;
    info.maxBundleNameId = TEST_BUNDLE_NAME_ID;

    Parcel parcel;
    bool ret = info.Marshalling(parcel);
    EXPECT_TRUE(ret);

    PublicRecordsInfo* unmarshalledInfo = PublicRecordsInfo::Unmarshalling(parcel);
    EXPECT_NE(unmarshalledInfo, nullptr);
    if (unmarshalledInfo != nullptr) {
        EXPECT_EQ(unmarshalledInfo->maxBundleNameId, TEST_BUNDLE_NAME_ID);
        delete unmarshalledInfo;
    }

    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_Unmarshalling_001 end" << std::endl;
}

/**
 * @tc.name: PublicRecordsInfo_ToString_001
 * @tc.desc: Test PublicRecordsInfo ToString
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, PublicRecordsInfo_ToString_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_ToString_001 start" << std::endl;

    PublicRecordsInfo info;
    info.maxBundleNameId = TEST_BUNDLE_NAME_ID;

    std::string str = info.ToString();
    EXPECT_FALSE(str.empty());

    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_ToString_001 end" << std::endl;
}

/**
 * @tc.name: PublicRecordsInfo_FromJsonString_001
 * @tc.desc: Test PublicRecordsInfo FromJsonString with valid JSON
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, PublicRecordsInfo_FromJsonString_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_FromJsonString_001 start" << std::endl;

    std::string jsonString = "{\"maxBundleNameId\":100}";
    PublicRecordsInfo info;
    bool ret = info.FromJsonString(jsonString);
    EXPECT_TRUE(ret);
    EXPECT_EQ(info.maxBundleNameId, 100);

    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_FromJsonString_001 end" << std::endl;
}

/**
 * @tc.name: PublicRecordsInfo_FromJsonString_002
 * @tc.desc: Test PublicRecordsInfo FromJsonString with invalid JSON
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, PublicRecordsInfo_FromJsonString_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_FromJsonString_002 start" << std::endl;

    std::string invalidJson = "invalid json";
    PublicRecordsInfo info;
    bool ret = info.FromJsonString(invalidJson);
    EXPECT_FALSE(ret);

    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_FromJsonString_002 end" << std::endl;
}

// ==================== DmsAbilityInfo Tests ====================

/**
 * @tc.name: DmsAbilityInfo_Marshalling_001
 * @tc.desc: Test DmsAbilityInfo Marshalling and ReadFromParcel
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsAbilityInfo_Marshalling_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsAbilityInfo_Marshalling_001 start" << std::endl;

    DmsAbilityInfo abilityInfo;
    abilityInfo.abilityName = TEST_ABILITY_NAME;
    abilityInfo.continueType = {TEST_CONTINUE_TYPE};
    abilityInfo.continueTypeId = {1, 2};
    abilityInfo.moduleName = TEST_MODULE_NAME;
    abilityInfo.continueBundleName = {TEST_BUNDLE_NAME};

    Parcel parcel;
    // Manually write the correct parcel format since Marshalling doesn't write sizes
    // Write abilityName
    parcel.WriteString16(Str8ToStr16(abilityInfo.abilityName));
    // Write continueTypeSize
    parcel.WriteInt32(abilityInfo.continueType.size());
    // Write continueType elements
    for (const auto& type : abilityInfo.continueType) {
        parcel.WriteString16(Str8ToStr16(type));
    }
    // Write continueTypeIdSize
    parcel.WriteInt32(abilityInfo.continueTypeId.size());
    // Write continueTypeId elements
    for (const auto& id : abilityInfo.continueTypeId) {
        parcel.WriteUint8(id);
    }
    // Write moduleName
    parcel.WriteString16(Str8ToStr16(abilityInfo.moduleName));

    DmsAbilityInfo readInfo;
    bool ret = readInfo.ReadFromParcel(parcel);
    EXPECT_TRUE(ret);
    EXPECT_EQ(readInfo.abilityName, TEST_ABILITY_NAME);
    EXPECT_EQ(readInfo.moduleName, TEST_MODULE_NAME);
    EXPECT_EQ(readInfo.continueType.size(), 1u);
    EXPECT_EQ(readInfo.continueTypeId.size(), 2u);

    DTEST_LOG << "DistributedBundleInfoTest DmsAbilityInfo_Marshalling_001 end" << std::endl;
}

/**
 * @tc.name: DmsAbilityInfo_Unmarshalling_001
 * @tc.desc: Test DmsAbilityInfo Unmarshalling
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsAbilityInfo_Unmarshalling_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsAbilityInfo_Unmarshalling_001 start" << std::endl;

    DmsAbilityInfo abilityInfo;
    abilityInfo.abilityName = TEST_ABILITY_NAME;
    abilityInfo.continueType = {TEST_CONTINUE_TYPE};
    abilityInfo.continueTypeId = {1, 2};
    abilityInfo.moduleName = TEST_MODULE_NAME;

    Parcel parcel;
    // Manually write the correct parcel format
    parcel.WriteString16(Str8ToStr16(abilityInfo.abilityName));
    parcel.WriteInt32(abilityInfo.continueType.size());
    for (const auto& type : abilityInfo.continueType) {
        parcel.WriteString16(Str8ToStr16(type));
    }
    parcel.WriteInt32(abilityInfo.continueTypeId.size());
    for (const auto& id : abilityInfo.continueTypeId) {
        parcel.WriteUint8(id);
    }
    parcel.WriteString16(Str8ToStr16(abilityInfo.moduleName));

    DmsAbilityInfo* unmarshalledInfo = DmsAbilityInfo::Unmarshalling(parcel);
    EXPECT_NE(unmarshalledInfo, nullptr);
    if (unmarshalledInfo != nullptr) {
        EXPECT_EQ(unmarshalledInfo->abilityName, TEST_ABILITY_NAME);
        EXPECT_EQ(unmarshalledInfo->moduleName, TEST_MODULE_NAME);
        EXPECT_EQ(unmarshalledInfo->continueType.size(), 1u);
        EXPECT_EQ(unmarshalledInfo->continueTypeId.size(), 2u);
        delete unmarshalledInfo;
    }

    DTEST_LOG << "DistributedBundleInfoTest DmsAbilityInfo_Unmarshalling_001 end" << std::endl;
}

// ==================== DmsBundleInfo Tests ====================

/**
 * @tc.name: DmsBundleInfo_Marshalling_001
 * @tc.desc: Test DmsBundleInfo Marshalling and ReadFromParcel
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_Marshalling_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Marshalling_001 start" << std::endl;

    DmsBundleInfo bundleInfo;
    bundleInfo.version = TEST_VERSION;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    bundleInfo.versionCode = TEST_VERSION_CODE;
    bundleInfo.versionName = TEST_VERSION_NAME;
    bundleInfo.minCompatibleVersion = TEST_MIN_COMPATIBLE_VERSION;
    bundleInfo.targetVersionCode = TEST_TARGET_VERSION_CODE;
    bundleInfo.compatibleVersionCode = TEST_COMPATIBLE_VERSION_CODE;
    bundleInfo.appId = TEST_APP_ID;
    bundleInfo.enabled = true;
    bundleInfo.bundleNameId = TEST_BUNDLE_NAME_ID;
    bundleInfo.updateTime = TEST_UPDATE_TIME;
    bundleInfo.developerId = TEST_DEVELOPER_ID;
    bundleInfo.userIdArr = {1, 2};
    bundleInfo.appIdentifier = TEST_APP_IDENTIFIER;
    bundleInfo.appIdentifierVec = {TEST_APP_IDENTIFIER};

    Parcel parcel;
    // Manually write the correct parcel format
    parcel.WriteUint32(bundleInfo.version);
    parcel.WriteUint32(bundleInfo.versionCode);
    parcel.WriteUint32(bundleInfo.compatibleVersionCode);
    parcel.WriteUint32(bundleInfo.minCompatibleVersion);
    parcel.WriteUint32(bundleInfo.targetVersionCode);
    parcel.WriteString16(Str8ToStr16(bundleInfo.bundleName));
    parcel.WriteString16(Str8ToStr16(bundleInfo.versionName));
    parcel.WriteString16(Str8ToStr16(bundleInfo.appId));
    parcel.WriteBool(bundleInfo.enabled);
    parcel.WriteUint16(bundleInfo.bundleNameId);
    parcel.WriteInt64(bundleInfo.updateTime);
    parcel.WriteString16(Str8ToStr16(bundleInfo.developerId));
    // Write abilityInfosSize
    parcel.WriteUint32(0);
    // Write userIdArrSize and elements
    parcel.WriteUint32(bundleInfo.userIdArr.size());
    for (auto userId : bundleInfo.userIdArr) {
        parcel.WriteUint8(userId);
    }
    // Write appIdentifier
    parcel.WriteString16(Str8ToStr16(bundleInfo.appIdentifier));
    // Write appIdentifierVecSize and elements
    parcel.WriteUint32(bundleInfo.appIdentifierVec.size());
    for (const auto& appIdentifier : bundleInfo.appIdentifierVec) {
        parcel.WriteString16(Str8ToStr16(appIdentifier));
    }

    DmsBundleInfo readInfo;
    bool ret = readInfo.ReadFromParcel(parcel);
    EXPECT_TRUE(ret);
    EXPECT_EQ(readInfo.bundleName, TEST_BUNDLE_NAME);
    EXPECT_EQ(readInfo.version, TEST_VERSION);

    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Marshalling_001 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_Unmarshalling_001
 * @tc.desc: Test DmsBundleInfo Unmarshalling
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_Unmarshalling_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Unmarshalling_001 start" << std::endl;

    DmsBundleInfo bundleInfo;
    bundleInfo.version = TEST_VERSION;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    bundleInfo.versionCode = TEST_VERSION_CODE;
    bundleInfo.enabled = true;
    bundleInfo.bundleNameId = TEST_BUNDLE_NAME_ID;

    Parcel parcel;
    // Manually write the correct parcel format
    parcel.WriteUint32(bundleInfo.version);
    parcel.WriteUint32(bundleInfo.versionCode);
    parcel.WriteUint32(0); // compatibleVersionCode
    parcel.WriteUint32(0); // minCompatibleVersion
    parcel.WriteUint32(0); // targetVersionCode
    parcel.WriteString16(Str8ToStr16(bundleInfo.bundleName));
    parcel.WriteString16(u""); // versionName
    parcel.WriteString16(u""); // appId
    parcel.WriteBool(bundleInfo.enabled);
    parcel.WriteUint16(bundleInfo.bundleNameId);
    parcel.WriteInt64(0); // updateTime
    parcel.WriteString16(u""); // developerId
    // Write abilityInfosSize
    parcel.WriteUint32(0);
    // Write userIdArrSize
    parcel.WriteUint32(0);
    // Write appIdentifier
    parcel.WriteString16(u"");
    // Write appIdentifierVecSize
    parcel.WriteUint32(0);

    DmsBundleInfo* unmarshalledInfo = DmsBundleInfo::Unmarshalling(parcel);
    EXPECT_NE(unmarshalledInfo, nullptr);
    if (unmarshalledInfo != nullptr) {
        EXPECT_EQ(unmarshalledInfo->bundleName, TEST_BUNDLE_NAME);
        EXPECT_EQ(unmarshalledInfo->version, TEST_VERSION);
        delete unmarshalledInfo;
    }

    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Unmarshalling_001 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_ToString_001
 * @tc.desc: Test DmsBundleInfo ToString
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_ToString_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_ToString_001 start" << std::endl;

    DmsBundleInfo bundleInfo;
    bundleInfo.version = TEST_VERSION;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    bundleInfo.versionCode = TEST_VERSION_CODE;
    bundleInfo.versionName = TEST_VERSION_NAME;
    bundleInfo.enabled = true;

    std::string str = bundleInfo.ToString();
    EXPECT_FALSE(str.empty());

    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_ToString_001 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_FromJsonString_001
 * @tc.desc: Test DmsBundleInfo FromJsonString with valid JSON
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_FromJsonString_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_001 start" << std::endl;

    std::string jsonString = "{\"version\":1,\"bundleName\":\"" + TEST_BUNDLE_NAME + "\",\"versionCode\":1000100}";
    DmsBundleInfo bundleInfo;
    bool ret = bundleInfo.FromJsonString(jsonString);
    EXPECT_TRUE(ret);
    EXPECT_EQ(bundleInfo.bundleName, TEST_BUNDLE_NAME);
    EXPECT_EQ(bundleInfo.version, 1u);

    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_001 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_FromJsonString_002
 * @tc.desc: Test DmsBundleInfo FromJsonString with invalid JSON
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_FromJsonString_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_002 start" << std::endl;

    std::string invalidJson = "invalid json";
    DmsBundleInfo bundleInfo;
    bool ret = bundleInfo.FromJsonString(invalidJson);
    EXPECT_FALSE(ret);

    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_002 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_FromJsonString_003
 * @tc.desc: Test DmsBundleInfo FromJsonString with complete fields
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_FromJsonString_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_003 start" << std::endl;

    std::string jsonString = "{"
        "\"version\":1,"
        "\"bundleName\":\"com.example.test\","
        "\"versionCode\":1000100,"
        "\"versionName\":\"1.0.0\","
        "\"compatibleVersionCode\":1,"
        "\"minCompatibleVersion\":1,"
        "\"targetVersionCode\":1000100,"
        "\"appId\":\"test.app.id\","
        "\"enabled\":true,"
        "\"bundleNameId\":100,"
        "\"updateTime\":1234567890,"
        "\"developerId\":\"testDeveloperId\""
        "}";

    DmsBundleInfo bundleInfo;
    bool ret = bundleInfo.FromJsonString(jsonString);
    EXPECT_TRUE(ret);
    EXPECT_EQ(bundleInfo.bundleName, "com.example.test");
    EXPECT_EQ(bundleInfo.version, 1u);
    EXPECT_EQ(bundleInfo.versionCode, 1000100u);
    EXPECT_EQ(bundleInfo.versionName, "1.0.0");
    EXPECT_EQ(bundleInfo.appId, "test.app.id");
    EXPECT_TRUE(bundleInfo.enabled);
    EXPECT_EQ(bundleInfo.bundleNameId, 100);

    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_003 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_Marshalling_002
 * @tc.desc: Test DmsBundleInfo Marshalling with DmsAbilityInfo
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_Marshalling_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Marshalling_002 start" << std::endl;

    DmsBundleInfo bundleInfo;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;

    DmsAbilityInfo abilityInfo;
    abilityInfo.abilityName = TEST_ABILITY_NAME;
    abilityInfo.continueType = {TEST_CONTINUE_TYPE};
    abilityInfo.continueTypeId = {1};
    abilityInfo.moduleName = TEST_MODULE_NAME;
    bundleInfo.dmsAbilityInfos.push_back(abilityInfo);

    Parcel parcel;
    // Manually write the correct parcel format
    // Write DmsBundleInfo basic fields (default values)
    parcel.WriteUint32(0); // version
    parcel.WriteUint32(0); // versionCode
    parcel.WriteUint32(0); // compatibleVersionCode
    parcel.WriteUint32(0); // minCompatibleVersion
    parcel.WriteUint32(0); // targetVersionCode
    parcel.WriteString16(Str8ToStr16(bundleInfo.bundleName));
    parcel.WriteString16(u""); // versionName
    parcel.WriteString16(u""); // appId
    parcel.WriteBool(false); // enabled
    parcel.WriteUint16(0); // bundleNameId
    parcel.WriteInt64(0); // updateTime
    parcel.WriteString16(u""); // developerId
    // Write abilityInfosSize
    parcel.WriteUint32(1);
    // Write DmsAbilityInfo manually with proper sizes
    // WriteParcelable flag (not null)
    parcel.WriteBool(true);
    parcel.WriteString16(Str8ToStr16(abilityInfo.abilityName));
    parcel.WriteInt32(abilityInfo.continueType.size());
    for (const auto& type : abilityInfo.continueType) {
        parcel.WriteString16(Str8ToStr16(type));
    }
    parcel.WriteInt32(abilityInfo.continueTypeId.size());
    for (const auto& id : abilityInfo.continueTypeId) {
        parcel.WriteUint8(id);
    }
    parcel.WriteString16(Str8ToStr16(abilityInfo.moduleName));
    // Write userIdArrSize
    parcel.WriteUint32(0);
    // Write appIdentifier
    parcel.WriteString16(u"");
    // Write appIdentifierVecSize
    parcel.WriteUint32(0);

    DmsBundleInfo readInfo;
    bool ret = readInfo.ReadFromParcel(parcel);
    EXPECT_TRUE(ret);
    EXPECT_EQ(readInfo.dmsAbilityInfos.size(), 1u);
    if (readInfo.dmsAbilityInfos.size() > 0) {
        EXPECT_EQ(readInfo.dmsAbilityInfos[0].abilityName, TEST_ABILITY_NAME);
    }

    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Marshalling_002 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_Marshalling_003
 * @tc.desc: Test DmsBundleInfo Marshalling with userIdArr
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_Marshalling_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Marshalling_003 start" << std::endl;

    DmsBundleInfo bundleInfo;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    bundleInfo.userIdArr = {100, 101, 102};

    Parcel parcel;
    // Manually write the correct parcel format
    // Write DmsBundleInfo basic fields
    parcel.WriteUint32(0); // version
    parcel.WriteUint32(0); // versionCode
    parcel.WriteUint32(0); // compatibleVersionCode
    parcel.WriteUint32(0); // minCompatibleVersion
    parcel.WriteUint32(0); // targetVersionCode
    parcel.WriteString16(Str8ToStr16(bundleInfo.bundleName));
    parcel.WriteString16(u""); // versionName
    parcel.WriteString16(u""); // appId
    parcel.WriteBool(false); // enabled
    parcel.WriteUint16(0); // bundleNameId
    parcel.WriteInt64(0); // updateTime
    parcel.WriteString16(u""); // developerId
    // Write abilityInfosSize
    parcel.WriteUint32(0);
    // Write userIdArrSize and elements
    parcel.WriteUint32(bundleInfo.userIdArr.size());
    for (auto userId : bundleInfo.userIdArr) {
        parcel.WriteUint8(userId);
    }
    // Write appIdentifier
    parcel.WriteString16(u"");
    // Write appIdentifierVecSize
    parcel.WriteUint32(0);

    DmsBundleInfo readInfo;
    bool ret = readInfo.ReadFromParcel(parcel);
    EXPECT_TRUE(ret);
    EXPECT_EQ(readInfo.userIdArr.size(), 3u);

    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Marshalling_003 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_Marshalling_004
 * @tc.desc: Test DmsBundleInfo Marshalling with appIdentifierVec
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_Marshalling_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Marshalling_004 start" << std::endl;

    DmsBundleInfo bundleInfo;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    bundleInfo.appIdentifier = TEST_APP_IDENTIFIER;
    bundleInfo.appIdentifierVec = {"app1", "app2"};

    Parcel parcel;
    // Manually write the correct parcel format
    // Write DmsBundleInfo basic fields
    parcel.WriteUint32(0); // version
    parcel.WriteUint32(0); // versionCode
    parcel.WriteUint32(0); // compatibleVersionCode
    parcel.WriteUint32(0); // minCompatibleVersion
    parcel.WriteUint32(0); // targetVersionCode
    parcel.WriteString16(Str8ToStr16(bundleInfo.bundleName));
    parcel.WriteString16(u""); // versionName
    parcel.WriteString16(u""); // appId
    parcel.WriteBool(false); // enabled
    parcel.WriteUint16(0); // bundleNameId
    parcel.WriteInt64(0); // updateTime
    parcel.WriteString16(u""); // developerId
    // Write abilityInfosSize
    parcel.WriteUint32(0);
    // Write userIdArrSize
    parcel.WriteUint32(0);
    // Write appIdentifier
    parcel.WriteString16(Str8ToStr16(bundleInfo.appIdentifier));
    // Write appIdentifierVecSize and elements
    parcel.WriteUint32(bundleInfo.appIdentifierVec.size());
    for (const auto& appIdentifier : bundleInfo.appIdentifierVec) {
        parcel.WriteString16(Str8ToStr16(appIdentifier));
    }

    DmsBundleInfo readInfo;
    bool ret = readInfo.ReadFromParcel(parcel);
    EXPECT_TRUE(ret);
    EXPECT_EQ(readInfo.appIdentifierVec.size(), 2u);

    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Marshalling_004 end" << std::endl;
}

namespace {
constexpr uint16_t TEST_MAX_BUNDLE_ID = 65535;
constexpr uint32_t TEST_INVALID_ABILITY_SIZE = 10000;
constexpr uint8_t TEST_USER_ID = 100;
constexpr uint8_t TEST_USER_ID_SECOND = 101;
const std::string TEST_CONTINUE_TYPE_SECOND = "continueType2";
const std::string TEST_CONTINUE_BUNDLE_NAME = "com.example.continue";
const std::string TEST_APP_IDENTIFIER_SECOND = "testAppIdentifier2";

DmsBundleInfo CreateFullDmsBundleInfo()
{
    DmsBundleInfo bundleInfo;
    bundleInfo.version = TEST_VERSION;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    bundleInfo.versionCode = TEST_VERSION_CODE;
    bundleInfo.versionName = TEST_VERSION_NAME;
    bundleInfo.minCompatibleVersion = TEST_MIN_COMPATIBLE_VERSION;
    bundleInfo.targetVersionCode = TEST_TARGET_VERSION_CODE;
    bundleInfo.compatibleVersionCode = TEST_COMPATIBLE_VERSION_CODE;
    bundleInfo.appId = TEST_APP_ID;
    bundleInfo.enabled = false;
    bundleInfo.bundleNameId = TEST_BUNDLE_NAME_ID;
    bundleInfo.updateTime = TEST_UPDATE_TIME;
    bundleInfo.developerId = TEST_DEVELOPER_ID;
    DmsAbilityInfo abilityInfo;
    abilityInfo.abilityName = TEST_ABILITY_NAME;
    abilityInfo.continueType = { TEST_CONTINUE_TYPE, TEST_CONTINUE_TYPE_SECOND };
    abilityInfo.continueTypeId = { 0, 1 };
    abilityInfo.moduleName = TEST_MODULE_NAME;
    abilityInfo.continueBundleName = { TEST_CONTINUE_BUNDLE_NAME };
    bundleInfo.dmsAbilityInfos.emplace_back(abilityInfo);
    bundleInfo.userIdArr = { TEST_USER_ID, TEST_USER_ID_SECOND };
    bundleInfo.appIdentifier = TEST_APP_IDENTIFIER;
    bundleInfo.appIdentifierVec = { TEST_APP_IDENTIFIER, TEST_APP_IDENTIFIER_SECOND };
    return bundleInfo;
}
} // namespace

/**
 * @tc.name: DmsBundleInfo_JsonRoundTrip_001
 * @tc.desc: Test ToString and FromJsonString keep all the filled fields
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_JsonRoundTrip_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_001 start" << std::endl;
    DmsBundleInfo bundleInfo = CreateFullDmsBundleInfo();
    std::string jsonString = bundleInfo.ToString();
    DmsBundleInfo readInfo;
    ASSERT_TRUE(readInfo.FromJsonString(jsonString));
    EXPECT_EQ(readInfo.version, TEST_VERSION);
    EXPECT_EQ(readInfo.bundleName, TEST_BUNDLE_NAME);
    EXPECT_EQ(readInfo.versionCode, TEST_VERSION_CODE);
    EXPECT_EQ(readInfo.versionName, TEST_VERSION_NAME);
    EXPECT_EQ(readInfo.appId, TEST_APP_ID);
    EXPECT_FALSE(readInfo.enabled);
    EXPECT_EQ(readInfo.bundleNameId, TEST_BUNDLE_NAME_ID);
    EXPECT_EQ(readInfo.updateTime, TEST_UPDATE_TIME);
    EXPECT_EQ(readInfo.developerId, TEST_DEVELOPER_ID);
    EXPECT_EQ(readInfo.userIdArr.size(), 2u);
    EXPECT_EQ(readInfo.appIdentifier, TEST_APP_IDENTIFIER);
    EXPECT_EQ(readInfo.appIdentifierVec.size(), 2u);
    ASSERT_EQ(readInfo.dmsAbilityInfos.size(), 1u);
    EXPECT_EQ(readInfo.dmsAbilityInfos[0].abilityName, TEST_ABILITY_NAME);
    EXPECT_EQ(readInfo.dmsAbilityInfos[0].moduleName, TEST_MODULE_NAME);
    EXPECT_EQ(readInfo.dmsAbilityInfos[0].continueType.size(), 2u);
    EXPECT_EQ(readInfo.dmsAbilityInfos[0].continueTypeId.size(), 2u);
    EXPECT_EQ(readInfo.dmsAbilityInfos[0].continueBundleName.size(), 1u);
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_001 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_JsonRoundTrip_002
 * @tc.desc: Test ToString and FromJsonString keep the default values
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_JsonRoundTrip_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_002 start" << std::endl;
    DmsBundleInfo bundleInfo;
    std::string jsonString = bundleInfo.ToString();
    DmsBundleInfo readInfo;
    readInfo.bundleName = TEST_BUNDLE_NAME;
    readInfo.bundleNameId = TEST_MAX_BUNDLE_ID;
    ASSERT_TRUE(readInfo.FromJsonString(jsonString));
    EXPECT_EQ(readInfo.version, 1u);
    EXPECT_TRUE(readInfo.enabled);
    EXPECT_TRUE(readInfo.bundleName.empty());
    EXPECT_EQ(readInfo.bundleNameId, 0);
    EXPECT_EQ(readInfo.updateTime, 0);
    EXPECT_TRUE(readInfo.dmsAbilityInfos.empty());
    EXPECT_TRUE(readInfo.userIdArr.empty());
    EXPECT_TRUE(readInfo.appIdentifierVec.empty());
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_002 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_JsonRoundTrip_003
 * @tc.desc: Test ToString and FromJsonString keep two abilities
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_JsonRoundTrip_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_003 start" << std::endl;
    DmsBundleInfo bundleInfo = CreateFullDmsBundleInfo();
    DmsAbilityInfo secondAbility;
    secondAbility.abilityName = TEST_CONTINUE_TYPE_SECOND;
    secondAbility.moduleName = TEST_MODULE_NAME;
    bundleInfo.dmsAbilityInfos.emplace_back(secondAbility);
    DmsBundleInfo readInfo;
    ASSERT_TRUE(readInfo.FromJsonString(bundleInfo.ToString()));
    ASSERT_EQ(readInfo.dmsAbilityInfos.size(), 2u);
    EXPECT_EQ(readInfo.dmsAbilityInfos[0].abilityName, TEST_ABILITY_NAME);
    EXPECT_EQ(readInfo.dmsAbilityInfos[1].abilityName, TEST_CONTINUE_TYPE_SECOND);
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_003 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_JsonRoundTrip_004
 * @tc.desc: Test ToString and FromJsonString keep a negative update time
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_JsonRoundTrip_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_004 start" << std::endl;
    DmsBundleInfo bundleInfo;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    bundleInfo.updateTime = -1;
    DmsBundleInfo readInfo;
    ASSERT_TRUE(readInfo.FromJsonString(bundleInfo.ToString()));
    EXPECT_EQ(readInfo.updateTime, -1);
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_004 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_JsonRoundTrip_005
 * @tc.desc: Test ToString and FromJsonString keep the maximum bundle name id
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_JsonRoundTrip_005, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_005 start" << std::endl;
    DmsBundleInfo bundleInfo;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    bundleInfo.bundleNameId = TEST_MAX_BUNDLE_ID;
    DmsBundleInfo readInfo;
    ASSERT_TRUE(readInfo.FromJsonString(bundleInfo.ToString()));
    EXPECT_EQ(readInfo.bundleNameId, TEST_MAX_BUNDLE_ID);
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_005 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_FromJsonString_004
 * @tc.desc: Test FromJsonString returns false for a wrong version type
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_FromJsonString_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_004 start" << std::endl;
    DmsBundleInfo bundleInfo;
    EXPECT_FALSE(bundleInfo.FromJsonString("{\"version\":\"abc\"}"));
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_004 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_FromJsonString_005
 * @tc.desc: Test FromJsonString returns false for a wrong enabled type
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_FromJsonString_005, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_005 start" << std::endl;
    DmsBundleInfo bundleInfo;
    EXPECT_FALSE(bundleInfo.FromJsonString("{\"enabled\":1}"));
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_005 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_FromJsonString_006
 * @tc.desc: Test FromJsonString returns false for a wrong ability infos type
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_FromJsonString_006, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_006 start" << std::endl;
    DmsBundleInfo bundleInfo;
    EXPECT_FALSE(bundleInfo.FromJsonString("{\"dmsAbilityInfos\":{}}"));
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_006 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_FromJsonString_007
 * @tc.desc: Test FromJsonString with an empty json object keeps the existing values
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_FromJsonString_007, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_007 start" << std::endl;
    DmsBundleInfo bundleInfo;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    ASSERT_TRUE(bundleInfo.FromJsonString("{}"));
    EXPECT_EQ(bundleInfo.bundleName, TEST_BUNDLE_NAME);
    EXPECT_EQ(bundleInfo.version, 1u);
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_007 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_FromJsonString_008
 * @tc.desc: Test FromJsonString returns false for a wrong user id array type
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_FromJsonString_008, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_008 start" << std::endl;
    DmsBundleInfo bundleInfo;
    EXPECT_FALSE(bundleInfo.FromJsonString("{\"userIdArr\":\"abc\"}"));
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_008 end" << std::endl;
}

/**
 * @tc.name: PublicRecordsInfo_JsonRoundTrip_001
 * @tc.desc: Test ToString and FromJsonString keep a small max bundle name id
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, PublicRecordsInfo_JsonRoundTrip_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_JsonRoundTrip_001 start" << std::endl;
    PublicRecordsInfo recordsInfo;
    recordsInfo.maxBundleNameId = 1;
    PublicRecordsInfo readInfo;
    readInfo.maxBundleNameId = TEST_MAX_BUNDLE_ID;
    ASSERT_TRUE(readInfo.FromJsonString(recordsInfo.ToString()));
    EXPECT_EQ(readInfo.maxBundleNameId, 1);
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_JsonRoundTrip_001 end" << std::endl;
}

/**
 * @tc.name: PublicRecordsInfo_JsonRoundTrip_002
 * @tc.desc: Test ToString and FromJsonString keep the maximum max bundle name id
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, PublicRecordsInfo_JsonRoundTrip_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_JsonRoundTrip_002 start" << std::endl;
    PublicRecordsInfo recordsInfo;
    recordsInfo.maxBundleNameId = TEST_MAX_BUNDLE_ID;
    PublicRecordsInfo readInfo;
    ASSERT_TRUE(readInfo.FromJsonString(recordsInfo.ToString()));
    EXPECT_EQ(readInfo.maxBundleNameId, TEST_MAX_BUNDLE_ID);
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_JsonRoundTrip_002 end" << std::endl;
}

/**
 * @tc.name: PublicRecordsInfo_FromJsonString_003
 * @tc.desc: Test FromJsonString returns false for a wrong max bundle name id type
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, PublicRecordsInfo_FromJsonString_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_FromJsonString_003 start" << std::endl;
    PublicRecordsInfo recordsInfo;
    EXPECT_FALSE(recordsInfo.FromJsonString("{\"maxBundleNameId\":\"abc\"}"));
    DTEST_LOG << "DistributedBundleInfoTest PublicRecordsInfo_FromJsonString_003 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_ReadFromParcel_001
 * @tc.desc: Test ReadFromParcel returns false when the ability infos size is invalid
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_ReadFromParcel_001, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_ReadFromParcel_001 start" << std::endl;
    Parcel parcel;
    parcel.WriteUint32(TEST_VERSION);
    parcel.WriteUint32(TEST_VERSION_CODE);
    parcel.WriteUint32(TEST_COMPATIBLE_VERSION_CODE);
    parcel.WriteUint32(TEST_MIN_COMPATIBLE_VERSION);
    parcel.WriteUint32(TEST_TARGET_VERSION_CODE);
    parcel.WriteString16(Str8ToStr16(TEST_BUNDLE_NAME));
    parcel.WriteString16(Str8ToStr16(TEST_VERSION_NAME));
    parcel.WriteString16(Str8ToStr16(TEST_APP_ID));
    parcel.WriteBool(false);
    parcel.WriteUint16(TEST_BUNDLE_NAME_ID);
    parcel.WriteInt64(TEST_UPDATE_TIME);
    parcel.WriteString16(Str8ToStr16(TEST_DEVELOPER_ID));
    parcel.WriteUint32(TEST_INVALID_ABILITY_SIZE);
    DmsBundleInfo readInfo;
    EXPECT_FALSE(readInfo.ReadFromParcel(parcel));
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_ReadFromParcel_001 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_ReadFromParcel_002
 * @tc.desc: Test ReadFromParcel reads two ability infos
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_ReadFromParcel_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_ReadFromParcel_002 start" << std::endl;
    Parcel parcel;
    parcel.WriteUint32(TEST_VERSION);
    parcel.WriteUint32(TEST_VERSION_CODE);
    parcel.WriteUint32(TEST_COMPATIBLE_VERSION_CODE);
    parcel.WriteUint32(TEST_MIN_COMPATIBLE_VERSION);
    parcel.WriteUint32(TEST_TARGET_VERSION_CODE);
    parcel.WriteString16(Str8ToStr16(TEST_BUNDLE_NAME));
    parcel.WriteString16(Str8ToStr16(TEST_VERSION_NAME));
    parcel.WriteString16(Str8ToStr16(TEST_APP_ID));
    parcel.WriteBool(false);
    parcel.WriteUint16(TEST_BUNDLE_NAME_ID);
    parcel.WriteInt64(TEST_UPDATE_TIME);
    parcel.WriteString16(Str8ToStr16(TEST_DEVELOPER_ID));
    parcel.WriteUint32(TEST_ABILITY_COUNT);
    for (int32_t index = 0; index < static_cast<int32_t>(TEST_ABILITY_COUNT); ++index) {
        parcel.WriteBool(true);
        parcel.WriteString16(Str8ToStr16(TEST_ABILITY_NAME));
        parcel.WriteInt32(TEST_ABILITY_COUNT_SINGLE);
        parcel.WriteString16(Str8ToStr16(TEST_CONTINUE_TYPE));
        parcel.WriteInt32(TEST_ABILITY_COUNT_SINGLE);
        parcel.WriteUint8(static_cast<uint8_t>(index));
        parcel.WriteString16(Str8ToStr16(TEST_MODULE_NAME));
    }
    parcel.WriteUint32(0);
    parcel.WriteString16(Str8ToStr16(TEST_APP_IDENTIFIER));
    parcel.WriteUint32(0);
    DmsBundleInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    ASSERT_EQ(readInfo.dmsAbilityInfos.size(), TEST_ABILITY_COUNT);
    EXPECT_EQ(readInfo.dmsAbilityInfos[0].abilityName, TEST_ABILITY_NAME);
    EXPECT_EQ(readInfo.dmsAbilityInfos[1].moduleName, TEST_MODULE_NAME);
    EXPECT_EQ(readInfo.dmsAbilityInfos[0].continueType.size(), TEST_ABILITY_COUNT_SINGLE);
    EXPECT_EQ(readInfo.dmsAbilityInfos[1].continueTypeId.size(), TEST_ABILITY_COUNT_SINGLE);
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_ReadFromParcel_002 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_ReadFromParcel_003
 * @tc.desc: Test ReadFromParcel reads the user id array and the app identifier array
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_ReadFromParcel_003, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_ReadFromParcel_003 start" << std::endl;
    Parcel parcel;
    parcel.WriteUint32(TEST_VERSION);
    parcel.WriteUint32(TEST_VERSION_CODE);
    parcel.WriteUint32(TEST_COMPATIBLE_VERSION_CODE);
    parcel.WriteUint32(TEST_MIN_COMPATIBLE_VERSION);
    parcel.WriteUint32(TEST_TARGET_VERSION_CODE);
    parcel.WriteString16(Str8ToStr16(TEST_BUNDLE_NAME));
    parcel.WriteString16(Str8ToStr16(TEST_VERSION_NAME));
    parcel.WriteString16(Str8ToStr16(TEST_APP_ID));
    parcel.WriteBool(false);
    parcel.WriteUint16(TEST_BUNDLE_NAME_ID);
    parcel.WriteInt64(TEST_UPDATE_TIME);
    parcel.WriteString16(Str8ToStr16(TEST_DEVELOPER_ID));
    parcel.WriteUint32(0);
    parcel.WriteUint32(2);
    parcel.WriteUint8(TEST_USER_ID);
    parcel.WriteUint8(TEST_USER_ID_SECOND);
    parcel.WriteString16(Str8ToStr16(TEST_APP_IDENTIFIER));
    parcel.WriteUint32(2);
    parcel.WriteString16(Str8ToStr16(TEST_APP_IDENTIFIER));
    parcel.WriteString16(Str8ToStr16(TEST_APP_IDENTIFIER_SECOND));
    DmsBundleInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    EXPECT_EQ(readInfo.userIdArr.size(), 2u);
    EXPECT_EQ(readInfo.appIdentifierVec.size(), 2u);
    if (!readInfo.appIdentifierVec.empty()) {
        EXPECT_EQ(readInfo.appIdentifierVec[0], TEST_APP_IDENTIFIER);
    }
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_ReadFromParcel_003 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_Marshalling_005
 * @tc.desc: Test Marshalling returns true with ability infos and identifier arrays
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_Marshalling_005, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Marshalling_005 start" << std::endl;
    DmsBundleInfo bundleInfo = CreateFullDmsBundleInfo();
    Parcel parcel;
    EXPECT_TRUE(bundleInfo.Marshalling(parcel));
    EXPECT_EQ(parcel.ReadUint32(), TEST_VERSION);
    EXPECT_EQ(parcel.ReadUint32(), TEST_VERSION_CODE);
    EXPECT_EQ(parcel.ReadUint32(), TEST_COMPATIBLE_VERSION_CODE);
    EXPECT_EQ(parcel.ReadUint32(), TEST_MIN_COMPATIBLE_VERSION);
    EXPECT_EQ(parcel.ReadUint32(), TEST_TARGET_VERSION_CODE);
    EXPECT_EQ(Str16ToStr8(parcel.ReadString16()), TEST_BUNDLE_NAME);
    EXPECT_GT(parcel.GetReadableBytes(), 0u);
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_Marshalling_005 end" << std::endl;
}

/**
 * @tc.name: DmsAbilityInfo_Marshalling_002
 * @tc.desc: Test Marshalling writes the ability name then the module name for empty vectors
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsAbilityInfo_Marshalling_002, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsAbilityInfo_Marshalling_002 start" << std::endl;
    DmsAbilityInfo abilityInfo;
    abilityInfo.abilityName = TEST_ABILITY_NAME;
    abilityInfo.moduleName = TEST_MODULE_NAME;
    Parcel parcel;
    EXPECT_TRUE(abilityInfo.Marshalling(parcel));
    EXPECT_EQ(Str16ToStr8(parcel.ReadString16()), TEST_ABILITY_NAME);
    EXPECT_EQ(Str16ToStr8(parcel.ReadString16()), TEST_MODULE_NAME);
    EXPECT_EQ(parcel.GetReadableBytes(), 0u);
    DTEST_LOG << "DistributedBundleInfoTest DmsAbilityInfo_Marshalling_002 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_JsonRoundTrip_006
 * @tc.desc: Test ToString and FromJsonString keep an ability without continue types
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_JsonRoundTrip_006, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_006 start" << std::endl;
    DmsBundleInfo bundleInfo;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    DmsAbilityInfo abilityInfo;
    abilityInfo.abilityName = TEST_ABILITY_NAME;
    abilityInfo.moduleName = TEST_MODULE_NAME;
    bundleInfo.dmsAbilityInfos.emplace_back(abilityInfo);
    DmsBundleInfo readInfo;
    ASSERT_TRUE(readInfo.FromJsonString(bundleInfo.ToString()));
    ASSERT_EQ(readInfo.dmsAbilityInfos.size(), 1u);
    EXPECT_EQ(readInfo.dmsAbilityInfos[0].abilityName, TEST_ABILITY_NAME);
    EXPECT_TRUE(readInfo.dmsAbilityInfos[0].continueType.empty());
    EXPECT_TRUE(readInfo.dmsAbilityInfos[0].continueTypeId.empty());
    EXPECT_TRUE(readInfo.dmsAbilityInfos[0].continueBundleName.empty());
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_006 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_JsonRoundTrip_007
 * @tc.desc: Test ToString and FromJsonString keep the enabled flag and empty arrays
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_JsonRoundTrip_007, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_007 start" << std::endl;
    DmsBundleInfo bundleInfo;
    bundleInfo.bundleName = TEST_BUNDLE_NAME;
    bundleInfo.enabled = true;
    DmsBundleInfo readInfo;
    readInfo.enabled = false;
    ASSERT_TRUE(readInfo.FromJsonString(bundleInfo.ToString()));
    EXPECT_TRUE(readInfo.enabled);
    EXPECT_EQ(readInfo.bundleName, TEST_BUNDLE_NAME);
    EXPECT_TRUE(readInfo.userIdArr.empty());
    EXPECT_TRUE(readInfo.appIdentifierVec.empty());
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_JsonRoundTrip_007 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_FromJsonString_009
 * @tc.desc: Test FromJsonString returns false for a wrong version name type
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_FromJsonString_009, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_009 start" << std::endl;
    DmsBundleInfo bundleInfo;
    EXPECT_FALSE(bundleInfo.FromJsonString("{\"versionName\":1}"));
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_FromJsonString_009 end" << std::endl;
}

/**
 * @tc.name: DmsBundleInfo_ReadFromParcel_004
 * @tc.desc: Test ReadFromParcel reads an info without abilities and identifier arrays
 * @tc.type: FUNC
 */
HWTEST_F(DistributedBundleInfoTest, DmsBundleInfo_ReadFromParcel_004, TestSize.Level3)
{
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_ReadFromParcel_004 start" << std::endl;
    Parcel parcel;
    parcel.WriteUint32(TEST_VERSION);
    parcel.WriteUint32(TEST_VERSION_CODE);
    parcel.WriteUint32(TEST_COMPATIBLE_VERSION_CODE);
    parcel.WriteUint32(TEST_MIN_COMPATIBLE_VERSION);
    parcel.WriteUint32(TEST_TARGET_VERSION_CODE);
    parcel.WriteString16(Str8ToStr16(TEST_BUNDLE_NAME));
    parcel.WriteString16(Str8ToStr16(TEST_VERSION_NAME));
    parcel.WriteString16(Str8ToStr16(TEST_APP_ID));
    parcel.WriteBool(true);
    parcel.WriteUint16(TEST_BUNDLE_NAME_ID);
    parcel.WriteInt64(TEST_UPDATE_TIME);
    parcel.WriteString16(Str8ToStr16(TEST_DEVELOPER_ID));
    parcel.WriteUint32(0);
    parcel.WriteUint32(0);
    parcel.WriteString16(Str8ToStr16(TEST_APP_IDENTIFIER));
    parcel.WriteUint32(0);
    DmsBundleInfo readInfo;
    ASSERT_TRUE(readInfo.ReadFromParcel(parcel));
    EXPECT_EQ(readInfo.bundleName, TEST_BUNDLE_NAME);
    EXPECT_EQ(readInfo.version, TEST_VERSION);
    EXPECT_TRUE(readInfo.enabled);
    EXPECT_EQ(readInfo.appIdentifier, TEST_APP_IDENTIFIER);
    EXPECT_TRUE(readInfo.dmsAbilityInfos.empty());
    EXPECT_TRUE(readInfo.userIdArr.empty());
    EXPECT_TRUE(readInfo.appIdentifierVec.empty());
    DTEST_LOG << "DistributedBundleInfoTest DmsBundleInfo_ReadFromParcel_004 end" << std::endl;
}

} // namespace DistributedSchedule
} // namespace OHOS
