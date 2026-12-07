# Change Log

All notable changes will be documented in this file.

## Head

## 1.2.1 &ndash; 2026-12-10

## 1.2.0 &ndash; 2026-11-14

### Changed

* Drop `--ws_api` (#658)

## 1.1.9 &ndash; 2026-10-18

### Fixed

* Synchronize WS with REST when downloading working orders (#650)

### Changed

* Support the USDT-M v5 protocol (#640)

## 1.1.8 &ndash; 2026-09-04

### Changed

* Exchange logon policy (experimental) (#625)

## 1.1.7 &ndash; 2026-08-08

### Fixed

* Failed to parse contract-info (#619)

## 1.1.6 &ndash; 2026-07-08

### Removed

* BREAKING CHANGE: Remove default URIs (#611)

### Changed

* BREAKING CHANGE: ClOrdID now using 3 bits for API and 3 bits for instance number (#607)

## 1.1.5 &ndash; 2026-06-06

### Fixed

* Incorrect mapping of `time_in_force=IOC` (#588)

## 1.1.4 &ndash; 2026-04-20

## 1.1.3 &ndash; 2026-03-12

## 1.1.2 &ndash; 2026-02-08

## 1.1.1 &ndash; 2025-12-14

## 1.1.0 &ndash; 2025-11-22

### Changed

* Renamed HTX (from Huobi)

## 1.0.9 &ndash; 2025-09-26

## 1.0.8 &ndash; 2025-08-16

## 1.0.7 &ndash; 2025-07-02

## 1.0.6 &ndash; 2025-05-16

## 1.0.5 &ndash; 2025-03-26

## 1.0.4 &ndash; 2024-12-30

## 1.0.3 &ndash; 2024-11-26

## 1.0.2 &ndash; 2024-07-14

## 1.0.1 &ndash; 2024-04-14

## 1.0.0 &ndash; 2024-03-16

## 0.9.9 &ndash; 2024-01-28

## 0.9.8 &ndash; 2023-11-20

## 0.9.7 &ndash; 2023-09-18

## 0.9.6 &ndash; 2023-07-22

## 0.9.5 &ndash; 2023-06-12

## 0.9.4 &ndash; 2023-05-04

## 0.9.3 &ndash; 2023-03-20

## 0.9.2 &ndash; 2023-02-22

## 0.9.1 &ndash; 2023-01-12

## 0.9.0 &ndash; 2022-12-22

## 0.8.9 &ndash; 2022-11-14

## 0.8.8 &ndash; 2022-10-04

## 0.8.7 &ndash; 2022-08-22

## 0.8.6 &ndash; 2022-07-18

## 0.8.5 &ndash; 2022-06-06

### Added

* New flag to control periodic download of reference data (#233)

### Changed

* Market data support for `--net_disconnect_on_idle_timeout`.

### Fixed

* TradeSummary now reported as number of lots (#220)

## 0.8.4 &ndash; 2022-05-14

### Changed

* Extend ReferenceData with `min_trade_vol` and `trade_vol_step_size` (#216)

## 0.8.3 &ndash; 2022-03-22

## 0.8.2 &ndash; 2022-02-18

### Added

* Support funding rates (#172)
* Add funding rate and index price (#162)

## 0.8.1 &ndash; 2022-01-16

## 0.8.0 &ndash; 2022-01-12

## 0.7.9 &ndash; 2021-12-08

## 0.7.8 &ndash; 2021-11-02

### Added

* Add `max_trade_vol` and `trade_vol_step_size` to ReferenceData (#100)

### Changed

* Interface to support binary data from web::socket
* ReferenceData currencies should follow FX conventions (#99)
* Replace `snapshot` (bool) with `update_type` (UpdateType) (#97)
* Moved signature handling to tools library (chore)

### Removed

* Remove custom literals (#110)
* Remove external rate-limiter mirroring from the REST connection (#83)

## 0.7.7 &ndash; 2021-09-20

### Changed

* Added HTTP `request_id` (#55)

## 0.7.6 &ndash; 2021-09-02

### Changed

* New order management interface (#25)

## 0.7.5 &ndash; 2021-08-08

## 0.7.4 &ndash; 2021-07-20

## 0.7.3 &ndash; 2021-07-06

## 0.7.2 &ndash; 2021-06-20

## 0.7.1 &ndash; 2021-05-30
