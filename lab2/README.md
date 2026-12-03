# Lab 2: "Audio Collection" (Personal Audio Library)

## 1. Purpose

An object model of a personal audio collection in C++17: artists, bands and listeners, tracks of several kinds
(songs, podcast episodes, audio books), albums, playlists, a play queue and history, a player with an equalizer,
physical media (CDs, vinyl), storage devices, licenses, subscriptions, concerts, reviews, statistics,
recommendations and CSV import/export.
The domain (`include/audio`, `src/domain`) is completely separated from the console interface (`include/cli`,
`src/cli`); all state is kept in memory for the current run.

## 2. Build, run and test (console only, no IDE)

```bash
cd lab_2_masha
pip install -r requirements-dev.txt              # clang-format, lizard, gcovr (cppcheck: apt/brew install cppcheck)

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release   # configure
cmake --build build                              # build audio_app and audio_tests
./build/audio_app                                # console menu
./build/audio_tests                              # unit tests (also: ctest --test-dir build)
./scripts/lint.sh                                # clang-format, cppcheck, cyclomatic complexity <= 5
./scripts/coverage.sh                            # tests + coverage (fails below 90 %)
```

On Windows (Visual Studio / Build Tools, PowerShell or cmd) the same build works with a multi-config generator:

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\audio_app.exe
```

`scripts/lint.sh` and `scripts/coverage.sh` are bash scripts: run them in Git Bash or WSL
(coverage instrumentation is enabled for GCC/Clang only; MSVC builds use `/W4`).

On macOS use `GCOV="xcrun llvm-cov gcov" ./scripts/coverage.sh`.
The release artifact `audio-collection-<os>.tar.gz` contains the single self-contained executable `audio_app`.

## 3. Project structure

```text
lab_2_masha/
├── include/audio/           # public headers of the domain (interface)
├── include/cli/             # console interface header
├── src/domain/              # implementation of the domain (no I/O)
├── src/cli/console.cpp      # Console - menu, input/output only
├── src/main.cpp             # entry point
├── tests/                   # unit tests with a tiny built-in test framework
├── scripts/                 # lint.sh, coverage.sh
├── CMakeLists.txt           # build, tests, optional coverage instrumentation
├── .clang-format            # code style (Google based, 4 spaces, 120 columns)
└── requirements-dev.txt     # clang-format, lizard, gcovr
```

CI/CD pipeline: `.github/workflows/lab2-masha.yaml` in the repository root (section 9).

## 4. Compliance with the quantitative requirements

| Requirement | Minimum | Actual |
|---|---|---|
| Classes | 50 | **52** (37 domain classes + 15 exceptions) |
| Fields (total, exceptions excluded) | 150 | **160** (149 private fields + 11 in `TrackInfo` / `TrackRecord`) |
| Unique behaviours (methods that are not getters/setters) | 100 | **234** unique by name |
| Associations between classes | 30 | **40** (see section 6) |
| Custom exceptions | 12 | **15** (see section 7) |

All fields are private (`name_`) and exposed through read-only getters; collections are returned as constant
references, so they can only be changed through class methods that validate their input.
Interface (`.hpp`) and implementation (`.cpp`) are separated.

## 5. Classes, fields and methods

The tables list the fields and the methods with domain behaviour. Plain getters are not listed.

### People

| Class | Parent | Fields | Methods (behaviour) |
|---|---|---|---|
| `Artist` | Person | biography, monthlyListeners, stageName, albumsReleased | `releaseAlbum`, `changeStageName`, `isKnownAs`, `describe`, `updateBiography`, `addListeners` |
| `Band` | — | country, disbandedYear, name, formedYear, members | `addMember`, `removeMember`, `hasMember`, `memberCount`, `yearsActive`, `disband`, `isActive` |
| `Composer` | Person | style, activeSince, instrument, worksCount | `addWork`, `isProlific`, `changeInstrument`, `changeStyle`, `setActiveSince` |
| `Listener` | Person | email, premium, favoriteGenre, listenedMinutes | `addListening`, `changeFavoriteGenre`, `isHeavyListener`, `changeEmail`, `upgradeToPremium` |
| `Person` | — | name, birthYear, country | `ageIn`, `isAdultIn`, `relocate`, `describe` |
| `Producer` | Person | awards, label, studio, producedTracks | `produceTrack`, `moveToStudio`, `describe`, `addAward`, `signWithLabel` |

### Media

| Class | Parent | Fields | Methods (behaviour) |
|---|---|---|---|
| `Album` | — | label, compilation, title, year, artist, tracks | `addTrack`, `removeTrack`, `findTrack`, `trackCount`, `totalDurationSeconds`, `isLongPlay`, `changeLabel`, `markCompilation` |
| `AudioBook` | Track | publisher, abridged, narrator, chapterCount, currentChapter | `advanceChapter`, `isFinished`, `progressPercent`, `kind`, `changePublisher`, `markAbridged` |
| `AudioFormat` | — | extension, container, name, lossless, maxBitrateKbps | `supportsBitrate`, `estimateSizeMb`, `isCompressed`, `changeExtension`, `hasExtension` |
| `Genre` | — | parentName, originYear, name, description, popularity | `increasePopularity`, `isMainstream`, `matches`, `updateDescription`, `setParent`, `isSubgenre`, `setOriginYear` |
| `Lyrics` | — | author, translated, text, language | `wordCount`, `contains`, `isInLanguage`, `setAuthor`, `markTranslated` |
| `PodcastEpisode` | Track | publishedYear, transcriptAvailable, showName, host, episodeNumber | `isPremiere`, `nextEpisodeNumber`, `kind`, `publish`, `attachTranscript` |
| `Rating` | — | stars, comment | `update`, `isPositive`, `hasComment` |
| `Song` | Track | explicit, lyrics | `attachLyrics`, `hasLyrics`, `markExplicit`, `kind` |
| `Track` | — | releaseYear, favorite, info, playCount | `play`, `rename`, `changeGenre`, `isLong`, `isBy`, `sizeMb`, `formattedDuration`, `kind`, `setReleaseYear`, `toggleFavorite` |

### Collection

| Class | Parent | Fields | Methods (behaviour) |
|---|---|---|---|
| `Library` | — | ownerName, createdYear, name, tracks, albums, artists | `addTrack`, `removeTrack`, `findTrack`, `addAlbum`, `addArtist`, `findArtist`, `trackCount`, `totalDurationSeconds`, `changeOwner`, `ageIn` |
| `PlayHistory` | — | capacity, entries | `record`, `last`, `countOf`, `size`, `clear` |
| `PlayQueue` | — | tracks, currentIndex, repeat | `enqueue`, `current`, `next`, `previous`, `setRepeat`, `clear`, `remaining`, `isEmpty` |
| `Playlist` | — | description, shared, name, owner, tracks | `add`, `remove`, `moveTrack`, `rename`, `clear`, `contains`, `size`, `totalDurationSeconds`, `updateDescription`, `share`, `unshare` |
| `SearchEngine` | — | library | `byTitle`, `byArtist`, `byGenre`, `longerThan`, `sortedByDuration` |
| `SmartPlaylist` | Playlist | autoRefresh, trackLimit, genreFilter, maxDurationSeconds | `accepts`, `tryAdd`, `changeFilter`, `toggleAutoRefresh`, `setTrackLimit` |
| `Tag` | — | color, pinned, label, tracks | `attach`, `detach`, `isAttached`, `usageCount`, `isPopular`, `recolor`, `pin` |

### Devices and physical media

| Class | Parent | Fields | Methods (behaviour) |
|---|---|---|---|
| `AudioPlayer` | — | shuffle, muted, name, volume, state, equalizer, queue | `play`, `pause`, `stop`, `setVolume`, `volumeUp`, `volumeDown`, `isPlaying`, `toggleShuffle`, `toggleMute` |
| `CompactDisc` | PhysicalMedia | discNumber, remastered, album | `fitsOnDisc`, `freeMinutes`, `describe`, `setDiscNumber`, `markRemastered` |
| `Equalizer` | — | enabled, balance, bass, mid, treble, preset | `setBands`, `applyPreset`, `reset`, `isFlat`, `toggle`, `setBalance` |
| `PhysicalMedia` | — | purchasePrice, purchaseYear, label, shelfCode, wearLevel | `wear`, `moveTo`, `isPlayable`, `describe`, `recordPurchase` |
| `StorageDevice` | — | readOnly, serialNumber, name, capacityMb, usedMb | `store`, `free`, `freeMb`, `usagePercent`, `isFull`, `lock`, `unlock`, `assignSerial` |
| `VinylRecord` | PhysicalMedia | limitedEdition, weightGrams, rpm | `isLongPlay`, `changeSpeed`, `describe`, `markLimited`, `setWeight` |

### Business

| Class | Parent | Fields | Methods (behaviour) |
|---|---|---|---|
| `Concert` | — | durationMinutes, cancelled, artist, venue, year, ticketsAvailable, ticketPrice | `sellTickets`, `isSoldOut`, `isUpcoming`, `changeVenue`, `extend`, `cancel` |
| `CsvExporter` | — | — | `toLine`, `exportLibrary` |
| `CsvImporter` | — | — | `parseLine`, `parseAll` |
| `License` | — | territory, transferable, holder, type, expiryYear | `isValidIn`, `requireValid`, `renew`, `changeTerritory`, `allowTransfer` |
| `Recommender` | — | library | `byGenre`, `similarTo`, `topPlayed` |
| `Review` | — | year, helpfulVotes, author, track, rating | `isPositive`, `edit`, `summary`, `voteHelpful`, `setYear` |
| `Statistics` | — | library | `totalPlays`, `averageDurationSeconds`, `mostPlayed`, `countByGenre`, `totalMinutes` |
| `Subscription` | — | autoRenew, trialDays, listener, plan, monthlyPrice, expiryYear, cancelled | `costFor`, `isActiveIn`, `upgrade`, `cancel`, `enableAutoRenew`, `disableAutoRenew`, `startTrial` |

### Facade

| Class | Parent | Fields | Methods (behaviour) |
|---|---|---|---|
| `CollectionSystem` | — | library, player, history, owner, genres, formats, playlists | `registerGenre`, `findGenre`, `findFormat`, `registerArtist`, `addTrack`, `removeTrack`, `importCsv`, `exportCsv`, `createPlaylist`, `findPlaylist`, `addToPlaylist`, `playlistNames`, `playTrack`, `search`, `recommend`, `report` |

## 6. Associations between classes

An association means a class stores another class in a field (`std::shared_ptr`) or accepts it as a parameter.

| # | Class | Linked with | Kind |
|---|---|---|---|
| 1 | `Track` | `AudioFormat` | field `format` |
| 2 | `Track` | `Genre` | field `genre` |
| 3 | `Track` | `Artist` | field `artist` |
| 4 | `Song` | `Lyrics` | field `lyrics` |
| 5 | `Band` | `Artist` | aggregation, `members` |
| 6 | `Album` | `Artist` | field `artist` |
| 7 | `Album` | `Track` | aggregation, `tracks` |
| 8 | `Playlist` | `Listener` | field `owner` |
| 9 | `Playlist` | `Track` | aggregation, `tracks` |
| 10 | `SmartPlaylist` | `Track` | parameter of `accepts` / `tryAdd` |
| 11 | `Tag` | `Track` | aggregation, `tracks` |
| 12 | `PlayQueue` | `Track` | aggregation, `tracks` |
| 13 | `PlayHistory` | `Track` | aggregation, `entries` |
| 14 | `Library` | `Track` | composition, `tracks` |
| 15 | `Library` | `Album` | composition, `albums` |
| 16 | `Library` | `Artist` | composition, `artists` |
| 17 | `SearchEngine` | `Library` | reference `library` |
| 18 | `Statistics` | `Library` | reference `library` |
| 19 | `Recommender` | `Library` | reference `library` |
| 20 | `Recommender` | `Track` | parameter of `similarTo` |
| 21 | `CsvExporter` | `Library`, `Track` | parameters of `exportLibrary`, `toLine` |
| 22 | `CsvImporter` | `TrackRecord` | result of `parseLine` |
| 23 | `AudioPlayer` | `Equalizer` | composition, `equalizer` |
| 24 | `AudioPlayer` | `PlayQueue` | composition, `queue` |
| 25 | `AudioPlayer` | `Track` | result of `play` |
| 26 | `CompactDisc` | `Album` | field `album` |
| 27 | `Subscription` | `Listener` | field `listener` |
| 28 | `Concert` | `Artist` | field `artist` |
| 29 | `Review` | `Listener` | field `author` |
| 30 | `Review` | `Track` | field `track` |
| 31 | `Review` | `Rating` | composition, `rating` |
| 32 | `CollectionSystem` | `Library` | composition, `library` |
| 33 | `CollectionSystem` | `AudioPlayer` | composition, `player` |
| 34 | `CollectionSystem` | `PlayHistory` | composition, `history` |
| 35 | `CollectionSystem` | `Genre` | registry, `genres` |
| 36 | `CollectionSystem` | `AudioFormat` | registry, `formats` |
| 37 | `CollectionSystem` | `Playlist` | registry, `playlists` |
| 38 | `CollectionSystem` | `Listener` | field `owner` |
| 39 | `Console` | `CollectionSystem` | reference `system` |
| 40 | `TrackInfo` | `AudioFormat`, `Genre`, `Artist` | aggregated parameters of `Track` |

**Inheritance:** `Artist`, `Composer`, `Producer`, `Listener` -> `Person`; `Song`, `PodcastEpisode`, `AudioBook` -> `Track`;
`SmartPlaylist` -> `Playlist`; `CompactDisc`, `VinylRecord` -> `PhysicalMedia`.
Virtual methods: `Person::describe`, `Track::kind`, `PhysicalMedia::describe`.

## 7. Exception hierarchy

There is a single root, `AudioException` (derived from `std::runtime_error`).

```text
AudioException
├── InvalidValueException
│   ├── InvalidDurationException
│   ├── InvalidRatingException
│   └── InvalidFormatException
├── DuplicateEntryException
├── NotFoundException
├── EmptyCollectionException
├── PlaylistException
├── PlaybackException
├── StorageCapacityException
├── LicenseException
├── DeviceException
├── SoldOutException
└── ImportException
```

| Exception | Raised when (examples) |
|---|---|
| `InvalidValueException` | empty name, non-positive number, out-of-range value, null pointer argument |
| `InvalidDurationException` | a track has a non-positive duration |
| `InvalidRatingException` | stars outside 1..5 |
| `InvalidFormatException` | bitrate is not supported by the audio format |
| `DuplicateEntryException` | a track, artist, member, genre or playlist is added twice |
| `NotFoundException` | track, playlist, genre, format or equalizer preset is missing |
| `EmptyCollectionException` | statistics or play queue of an empty collection |
| `PlaylistException` | wrong track position when moving inside a playlist |
| `PlaybackException` | nothing to play, end of queue, finished audio book |
| `StorageCapacityException` | not enough free space on a storage device |
| `LicenseException` | expired license or wrong renewal year |
| `DeviceException` | writing to a read-only storage device |
| `SoldOutException` | more concert tickets requested than available |
| `ImportException` | wrong field count or a non-numeric field in a CSV line |

## 8. Working scenarios (`CollectionSystem` and console)

Console menu (`./build/audio_app`):

| Item | Actions |
|---|---|
| 1. Add track | title, artist, genre, duration, bitrate; artist and genre are registered automatically |
| 2. List tracks | all tracks with duration |
| 3. Search tracks | case-insensitive search by title |
| 4. Remove track | delete a track from the library |
| 5. Create playlist | new named playlist |
| 6. Add track to playlist | duplicates are rejected |
| 7. Show playlists | playlists with track counts |
| 8. Play track | queue, player, history and genre popularity are updated |
| 9. Recommendations | tracks of the same genre |
| 10. Import CSV | `title;artist;genre;seconds;bitrate` lines |
| 11. Export CSV | prints the library as CSV |
| 12. Report | tracks, total minutes, plays, playlists |

The console only reads input, calls `CollectionSystem` methods and prints the result.
Input and output streams are passed to the constructor, so the menu is covered by automated tests.

## 9. Testing and CI/CD

- **Tests:** 101 unit tests (`tests/`), a tiny framework in `tests/test_framework.hpp` (no external dependencies).
  Every group of model classes has its own test file; the console is tested through string streams.
- **Coverage:** line coverage about **99 %** (`gcovr`), `./scripts/coverage.sh` fails below 90 %.
- **Pipeline** (`.github/workflows/lab2-masha.yaml`, runs on changes in `lab_2_masha/`):
  1. `lint` - `clang-format --dry-run --Werror`, `cppcheck`, `lizard -C 5 -L 20` (cyclomatic complexity at most 5,
     function length at most 20 lines);
  2. `test` - build with coverage instrumentation, run the tests, fail below 90 %, save `coverage.xml`;
  3. `build` - Release build on Linux, macOS and Windows, unit tests, smoke run of `audio_app`, artifact upload;
  4. `release` - on push to `main`, the binaries and the source archive are published to **Releases**
     (tag `lab2-masha-<number>`).

## 10. Code quality

- Cyclomatic complexity of every function is at most 5, functions are at most 20 lines, lines are up to 120 characters.
- Numeric values are named constants (`include/audio/constants.hpp` and local `constexpr` values).
- Nesting is at most 3 levels; the compiler runs with `-Wall -Wextra -Wpedantic -Werror`.
- A uniform formatting style is enforced by `clang-format`.
