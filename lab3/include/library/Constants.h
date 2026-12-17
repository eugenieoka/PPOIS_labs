#pragma once

namespace library::constants {

inline constexpr double kEpsilon = 1e-9;
inline constexpr double kCentsPerCurrencyUnit = 100.0;
inline constexpr int kCurrencyCodeLength = 3;

inline constexpr int kMinYear = 1000;
inline constexpr int kMaxYear = 9999;
inline constexpr int kMonthsPerYear = 12;
inline constexpr int kFebLeapDay = 29;
inline constexpr int kDaysPerYear = 365;
inline constexpr int kLeapYearDivisor = 4;
inline constexpr int kCenturyDivisor = 100;
inline constexpr int kFourCenturyDivisor = 400;

inline constexpr int kIsbn10Length = 10;
inline constexpr int kIsbn13Length = 13;
inline constexpr int kDaysPerDailyIssue = 1;
inline constexpr int kDaysPerWeek = 7;
inline constexpr int kDaysPerMonth = 30;
inline constexpr int kDaysPerQuarter = 91;
inline constexpr int kLongAudioMinutes = 600;
inline constexpr int kMinutesPerHour = 60;
inline constexpr int kIsbn10Modulus = 11;
inline constexpr int kIsbn13Modulus = 10;
inline constexpr int kIsbnCheckDigitX = 10;
inline constexpr int kIsbn13WeightAlternate = 3;
inline constexpr int kIsbn13GroupPrefixLength = 3;
inline constexpr int kIsbn13RegistrantLength = 1;
inline constexpr int kIsbn13PublicationLength = 3;
inline constexpr int kIsbn13TitleLength = 5;
inline constexpr int kIsbn10GroupLength = 1;
inline constexpr int kIsbn10RegistrantLength = 3;
inline constexpr int kIsbn10PublicationLength = 5;

inline constexpr int kMinPhoneDigits = 10;
inline constexpr int kMaxPhoneDigits = 15;
inline constexpr int kMaxEmailLength = 254;
inline constexpr char kAtSign = '@';
inline constexpr char kDotSign = '.';

inline constexpr int kMinCatalogYear = 1450;
inline constexpr int kMaxCatalogYear = 2100;
inline constexpr int kMinPages = 1;
inline constexpr int kMinEdition = 1;

inline constexpr int kMinShelfCapacity = 1;
inline constexpr int kMinShelfCodeLength = 1;
inline constexpr int kMinHallNameLength = 1;

inline constexpr int kCardValidityYears = 3;
inline constexpr int kAdultBorrowLimit = 5;
inline constexpr int kStudentBorrowLimit = 7;
inline constexpr int kChildBorrowLimit = 3;
inline constexpr int kAdultLoanDays = 14;
inline constexpr int kStudentLoanDays = 21;
inline constexpr int kChildLoanDays = 7;
inline constexpr int kDefaultLoanDays = 14;
inline constexpr int kDefaultRenewalDays = 7;
inline constexpr int kDefaultRenewalLimit = 2;
inline constexpr int kReadingRoomMaxDays = 1;
inline constexpr int kInterlibraryLoanDays = 30;
inline constexpr double kStudentFineDiscountRate = 0.25;

inline constexpr double kDefaultDailyFineRate = 10.0;
inline constexpr double kDefaultMaxFine = 500.0;
inline constexpr int kDefaultGraceDays = 1;
inline constexpr double kLostItemMultiplier = 1.5;
inline constexpr double kRareBookInsuranceRate = 0.02;
inline constexpr double kStandardReplacementFeeRate = 1.0;

inline constexpr int kMaxReservationHoldDays = 3;
inline constexpr int kMinRating = 1;
inline constexpr int kMaxRating = 5;
inline constexpr int kPositiveRatingThreshold = 4;
inline constexpr int kMinReviewLength = 1;
inline constexpr int kMaxReviewLength = 500;

inline constexpr int kMinAcquisitionQuantity = 1;
inline constexpr int kMaxAcquisitionQuantity = 100;
inline constexpr int kNotificationPreviewLength = 40;
inline constexpr int kRecentEventLimit = 10;
inline constexpr int kTopRankingLimit = 5;
inline constexpr double kHealthyAvailabilityRate = 0.7;
inline constexpr double kHealthyFineCollectionRate = 0.8;

} // namespace library::constants
