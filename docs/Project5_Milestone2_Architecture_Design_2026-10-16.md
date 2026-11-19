# Project 5 Architecture and Design

CS410 Milestone 2 | University Equipment Lending System | October 16, 2026

Prepared for the Project 5 team. Integrated by Haotao Wang (Toby).

The system helps authorized university staff find equipment, check it out to eligible borrowers, process returns, and retain lending history. This document describes the proposed C++ architecture before full implementation. It covers the main classes, UML, workflow, design decisions, requirement mapping, project structure, and open questions.

DJ confirmed the category getter, live-lookup rule and return mapping at 22:50 ET. Kivbin accepted all three and the interface-alignment changes at 23:13. Inferno confirmed responsibility for Loan and checkout/return, accepted the return mapping, and supplied further proposals at 23:19. His new proposals remain pending team confirmation. Unresolved details are retained in Section 7; contributor confirmation does not imply unanimous approval.

## 1. Classes and responsibilities

| Class or component | Responsibility |
|---|---|
| Equipment | One physical item. Stores assetTag, name, category, model, serialNumber and status. Provides read access and protects equipment state changes. |
| EquipmentType | Policy for a category: loan days and any faculty-only restriction. Calculates due dates and checks type restrictions. Exact policy values are open. |
| Borrower | A borrower record: borrowerId, name, email, borrowerType and status. Supports eligibility rules using current borrowing information. |
| Loan | One borrowing event with item/borrower IDs and dates. Inferno proposes isClosed(), an optional ReturnRecord, overdue checks and rejection of repeated closure. |
| ReturnRecord | Return date, condition and required damage description. Records the outcome of one valid return and belongs to its Loan. |
| EquipmentInventory | The authoritative equipment collection and type catalog. Adds, finds and searches equipment; rejects duplicate asset tags and validates category keys. |
| BorrowerRegistry | Registers and stores borrowers by ID, rejects duplicate IDs, and provides lookup. Required-field and identity-validation rules need confirmation. |
| LendingService | Coordinates checkout/return and retained Loan history. Inferno proposes supplying active-loan counts and overdue context to Borrower, returning Loan copies and reporting failures with exceptions. |
| SearchResult and caller | SearchResult contains status and copies of matches. The staff-facing caller collects input, displays results and explains errors. |

EquipmentStatus has Available, OnLoan, UnderMaintenance, Damaged and Retired. ReturnCondition has Good, MinorDamage, MajorDamage and MissingParts. SearchStatus has Success, InvalidKeyword and InvalidCategory. SearchResult and these enums are supporting types rather than additional domain entities.

assetTag is the university's unique identifier for a physical item. serialNumber is its manufacturer identifier. model identifies a product model and can be shared by many items. category identifies the lending-policy catalog entry; it is not the model or serial number.

<!-- pagebreak -->

## 2. Inventory and search UML

This diagram presents the candidate value-storage design. Inventory owns authoritative record values; SearchResult owns separate copies. The asset-tag map, catalog keys and ownership choice remain shared decisions in Section 7. Filled diamonds show composition; dashed arrows show dependency.

```mermaid
classDiagram
    class EquipmentInventory {
        -map~string, Equipment~ items
        -map~string, EquipmentType~ types
        +add(equipment) void
        +findByAssetTag(tag) Equipment*
        +getType(category) const EquipmentType*
        +searchEquipment(keyword, category) SearchResult
    }
    class Equipment {
        -string assetTag
        -string name
        -string category
        -string model
        -string serialNumber
        -EquipmentStatus status
        +isAvailable() bool
        +getAssetTag() string
        +getName() string
        +getModel() string
        +getCategory() string
        +markCheckedOut() void
        +markReturned(condition) void
        +markDamaged() void
    }
    class EquipmentType {
        -string typeName
        -int maxLoanDays
        -bool facultyOnly
        +calculateDueDate(startDate) Date
        +isAllowedFor(borrower) bool
    }
    class SearchResult {
        +SearchStatus status
        +vector~Equipment~ matches
    }
    class SearchStatus {
        <<enumeration>>
        Success
        InvalidKeyword
        InvalidCategory
    }
    EquipmentInventory "0..1" *-- "0..*" Equipment : owns record values
    EquipmentInventory "0..1" *-- "0..*" EquipmentType : owns policy values
    EquipmentInventory ..> SearchResult : returns
    Equipment ..> EquipmentType : resolves category key
    SearchResult "0..1" *-- "0..*" Equipment : owns separate copies
    SearchResult ..> SearchStatus : status type
```

An Equipment object has at most one composite owner in total. Inventory records and result copies are distinct objects, even when assetTag matches. Destroying a result destroys its copies, not the authoritative records. A category key refers to shared policy data without giving a result copy mutable ownership of that policy.

The diagram abbreviates parameters. DJ and Kivbin confirmed a const category getter; `std::string getCategory() const;` is a candidate by-value declaration. Inferno proposes `markReturned(ReturnCondition)`. Exact shared-header declarations remain open in Section 7. The search declaration is:

```cpp
SearchResult searchEquipment(
    const std::string& keyword,
    const std::string& category = ""
) const;
```

<!-- pagebreak -->

## 3. Borrower and lending UML

LendingService uses authoritative inventory and borrower records. It is proposed to hold Loan values; a separate LoanRegistry remains an alternative. Equipment is the same record type shown in Section 2. Loan stores assetTag and borrowerId as links, not ownership of those objects.

```mermaid
classDiagram
    class LendingService {
        -vector~Loan~ loans
        +checkOut(assetTag, borrowerId) Loan
        +processReturn(assetTag, record) void
        +countActiveLoans(borrowerId) int
        +hasOverdueLoans(borrowerId, today) bool
    }
    class BorrowerRegistry {
        -map~string, Borrower~ borrowers
        +registerBorrower(borrower) void
        +findById(id) Borrower*
    }
    class Borrower {
        -string borrowerId
        -string name
        -string email
        -string borrowerType
        -string status
        +isEligible() bool
        +canBorrowMore(activeLoans) bool
    }
    class Loan {
        -string loanId
        -string assetTag
        -string borrowerId
        -Date checkoutDate
        -Date dueDate
        -optional~ReturnRecord~ returnRecord
        +isClosed() bool
        +isOverdue(today) bool
        +closeLoan(returnRecord) void
    }
    class ReturnRecord {
        -Date returnDate
        -ReturnCondition condition
        -string damageDescription
        +requiresMaintenance() bool
    }
    class Equipment
    class EquipmentInventory
    LendingService ..> EquipmentInventory : uses
    LendingService ..> BorrowerRegistry : uses
    LendingService "0..1" *-- "0..*" Loan : keeps history
    BorrowerRegistry "0..1" *-- "0..*" Borrower : candidate value ownership
    Loan "0..*" --> "1" Equipment : assetTag
    Loan "0..*" --> "1" Borrower : borrowerId
    Loan "1" *-- "0..1" ReturnRecord : optional return
```

Each Loan links to one item and one borrower. Inferno proposes an optional ReturnRecord, isClosed(), and closeLoan() rejecting an already closed Loan. Returned Loans are copies, not pointers into the vector. A simple counter produces IDs such as L-0001; persistence and restart uniqueness remain open. Retiring an item must preserve referenced history.

Inferno's Loan proposal, pending team confirmation: checkOut() and processReturn() throw std::runtime_error with clear messages for unavailable items, ineligibility, excess loans, no active Loan or repeated return. No additional result types are proposed for these operations. LendingService supplies countActiveLoans() and hasOverdueLoans(borrowerId, today) to Borrower's checks. Exact Borrower signatures remain open; activity alone does not establish eligibility. Lookup pointers still represent borrowed live access or null.

<!-- pagebreak -->

## 4. Search checkout and return workflow

Search trims only leading and trailing ordinary spaces from keyword and preserves internal spaces. Validate keyword first: an empty trimmed keyword returns InvalidKeyword even when category is also invalid. An omitted or empty category searches all equipment. Otherwise use a canonical catalog key, matched exactly without case conversion, trimming or aliases. An unknown key returns InvalidCategory; a known category with no items is valid.

Match the whole keyword as a case-insensitive substring in name OR model, checking fields separately. Do not join fields or split the keyword into terms. Include each matching physical item once and retain distinct asset tags with the same name/model. Preserve original display text and guarantee no fixed result order. Model matching and optional category are extensions to the name-search baseline; shared scope confirmation remains open.

| SearchStatus | Result and caller behavior |
|---|---|
| Success | Return all matching Equipment copies, possibly none. Display the items or No matching equipment found. |
| InvalidKeyword | Return no matches and ask for a valid keyword. |
| InvalidCategory | Return no matches and ask for an existing category. |

Search is read-only and may show OnLoan items. Checkout relooks up the selected assetTag. DJ and Kivbin confirmed reacquiring borrowed inventory access after the next add/remove/retire call; exact declarations and failed-call treatment remain open.

LendingService checks staff authorization, live availability, borrower activity, loan limit, overdue context and type restrictions, then calculates the due date. Inferno proposes completing all checks before mutation, adding the Loan, then calling markCheckedOut(). If that update fails, remove the new Loan so both changes succeed or neither remains. This rollback strategy awaits team confirmation; it must also handle any partial equipment mutation safely.

For a return, find the active Loan, reject a repeated return, validate condition and require a non-Good damage description. Inferno proposes closing the Loan, then calling markReturned(ReturnCondition) on the live item. If the second step fails, consistency is unresolved; see Section 7. DJ, Kivbin and Inferno explicitly support this mapping:

| ReturnCondition | EquipmentStatus after a valid return | Follow-up |
|---|---|---|
| Good | Available | Normal return after validation |
| MinorDamage | UnderMaintenance | Staff can later set Damaged or Retired when appropriate |
| MajorDamage | UnderMaintenance | Same non-lendable path |
| MissingParts | UnderMaintenance | Same non-lendable path |

Inferno proposes isOverdue(today) = !isClosed() AND today > dueDate. The due date itself is not overdue. Use date-only comparison in one agreed time zone, with both eligibility and the overdue view calling Loan::isOverdue(today). Team adoption and the actual time zone, periods and calendar rules remain open.

<!-- pagebreak -->

## 5. Design decisions containers and evaluation

Use composition for owned record collections, independent SearchResult copies, and Loan's optional ReturnRecord. Inventory is not a kind of Equipment. Loan does not own its borrower or physical item. EquipmentType expresses lending differences as policy data rather than Laptop/Camera subclasses. borrowerType expresses Student/Faculty differences while their behavior can share one Borrower class.

| Collection | Proposed owner and STL container | Reason |
|---|---|---|
| Equipment | EquipmentInventory; map<string, Equipment>, key = assetTag | One authoritative value per unique tag; direct checkout lookup. Shared storage choice remains open. |
| Equipment policies | EquipmentInventory; map<string, EquipmentType>, key = typeName | Validates category keys, including categories with no items. Exact vocabulary remains open. |
| Borrowers | BorrowerRegistry; map<string, Borrower>, key = borrowerId | Unique registration and direct lookup. |
| Loan history | LendingService; vector<Loan> | Retain borrowing events and scan active/overdue records. Final owner remains open. |
| Search matches | SearchResult; vector<Equipment> | Independent copies retain separate same-name items; no fixed ordering contract. |

An asset-tag map supports category filtering by scanning item values. A category-to-vector map is an alternative with different lookup/update costs; no second authoritative equipment copy is planned. Map traversal may happen to produce tag order, but search does not promise it. Retained history can be closed or archived without deleting events. Do not cache pointers into a growing vector without a separate lifetime design.

### Planned design and acceptance checks

| Scenario | Expected result |
|---|---|
| Empty/spaces keyword and invalid category | InvalidKeyword wins; inventory unchanged. |
| Different keyword case or surrounding spaces | Same matching membership after keyword normalization. |
| Valid category with no equipment | Success and empty matches, not InvalidCategory. |
| Same name/model, different asset tags | Keep both items; an item matching both fields appears once. |
| Keyword spans name and model | No cross-field match by concatenation. |
| Caller edits copies; item changes after search | Inventory unaffected; checkout rechecks live state. |
| Failed checkout or repeated return | Exercise proposed exception/rollback behavior; reject repeated closure. |
| Equipment update fails during return | Verify no closed-Loan/stale-item mismatch once the open consistency design is resolved. |
| Non-Good return | Description required; apply the mapping supported by DJ, Kivbin and Inferno. |

The one-minute lending target will be evaluated with a representative staff task: find/select an available item, identify an existing borrower and complete checkout. Measure elapsed time to confirmation and record unnecessary steps/errors against a 60-second target. Exact protocol is open. These are planned evaluations; product tests and timing measurements have not been executed for this design milestone.

<!-- pagebreak -->

## 6. Requirement mapping and project structure

| Requirement or issue | Responsible components | Design response |
|---|---|---|
| Name search, all matches and input errors; #1/#18 | Inventory, Equipment, SearchResult, caller | Read-only search, complete results and explicit status/no-match handling. |
| Model matching and optional category | Inventory, Equipment, EquipmentType | Scope extension with separate-field matching and catalog validation; final shared scope is open. |
| Add/update/retire; unique tags; #2/#4/#5/#17 | Inventory, Equipment, EquipmentType | Shared item fields include serialNumber; assetTag is unique. Update/retire interfaces remain open. |
| Borrower registration/eligibility; #3/#11/#19 | Registry, Borrower, LendingService | Required identity fields; Inferno proposes supplying active-loan count and overdue context. Exact checks remain open. |
| Checkout and loan periods; #14/#20 | LendingService, Loan, Equipment, Borrower, EquipmentType | Live checks first; Inferno proposes exception reporting and Loan rollback if equipment update fails. |
| Return condition; #15/#21 | LendingService, Loan, ReturnRecord, Equipment | One return record, non-Good description and non-lendable damage outcome. |
| Availability and overdue; #16 | Inventory, Equipment, LendingService, Loan | Current item state; proposed date-only !isClosed() and today > dueDate rule. |
| Preserve loan/return history; #6 | LendingService, Loan, ReturnRecord | Keep completed events and referenced identifiers. |
| Authorized staff operations; #12 | Staff-facing boundary, LendingService | Check authorization before mutations; final identity/permission interface is open. |
| One-minute checkout; #13 | Staff-facing workflow, LendingService | Planned timed staff task in Section 5; evaluation protocol remains open. |

```text
equipment-lending/
  README.md
  CMakeLists.txt
  include/
    Equipment.hpp              EquipmentType.hpp
    EquipmentInventory.hpp     Borrower.hpp
    BorrowerRegistry.hpp       Loan.hpp
    ReturnRecord.hpp           LendingService.hpp
    SearchResult.hpp           # also defines SearchStatus
  src/
    main.cpp
    .cpp implementations where needed
  tests/
    search_tests.cpp           checkout_tests.cpp
    return_tests.cpp
  docs/
    design.md
```

SearchStatus and SearchResult share SearchResult.hpp. Declare searchEquipment in EquipmentInventory.hpp and implement it in EquipmentInventory.cpp; put its default argument only in the declaration. Related auxiliary types may share a header, and a header-only result type does not require a .cpp. This is the planned layout; final build/file conventions remain open.

<!-- pagebreak -->

## 7. Assumptions and open design questions

The current architecture assumes C++ and a staff-facing workflow. EquipmentType represents lending policy; exact periods and restrictions require product-owner input. Students holding 2 items and faculty 5 is an earlier proposed assumption, not an approved requirement. This document does not use those numbers as confirmed limits.

DJ and Kivbin confirmed the getter, lookup rule and return mapping; Inferno also accepted the mapping and confirmed Loan/checkout/return responsibility. Kivbin accepted the alignment changes and broadly approved the draft. Inferno explicitly marked his additional details as proposals pending team confirmation. Full-team agreement is not recorded; unanswered questions remain open:

| Area | Open question |
|---|---|
| Shared search scope | Kivbin accepts the alignment changes. Are model/category scope, SearchResult and no fixed ordering accepted by the remaining contributors? |
| Storage and ownership | Kivbin supports the draft. Finalize value ownership/catalog and Loan-history owner; Inferno proposes returned Loan copies and counter IDs. How do IDs remain unique after restart? |
| Category and text rules | What are canonical type/category keys? Are exact category keys accepted? How should tabs, Unicode whitespace and non-ASCII case matching behave? |
| Equipment interfaces | Finalize shared-header types and failed-mutation pointer rules. Adopt Inferno's markReturned(ReturnCondition) signature? Getter/lookup have DJ and Kivbin support; mapping also has Inferno support. |
| Borrower and Loan collaboration | Adopt Inferno's active/overdue context, runtime_error reporting and checkout rollback? Finalize Borrower signatures and rollback guarantees if equipment changes partially before failure. |
| Dates and lending policy | Adopt Inferno's date-only, open-Loan and today > dueDate rule? Choose the common time zone, limits, periods, faculty-only categories and weekend/holiday rules. |
| Return failure consistency | Inferno proposes closing Loan before markReturned(condition). If equipment update fails, how are Loan, ReturnRecord and item state restored together? Rollback or a guaranteed non-throwing update is not yet specified. |
| Return policy and history | Who authorizes maintenance/retirement? How are loss, fines and damage handled, and identifiers retained if removal is supported? |
| Staff entry and evaluation | How is staff authorization represented and denied? What is the precise timed-task protocol for the one-minute goal? |
| Additional lookup and build | Is category-only browsing or exact tag/serial lookup needed beyond this search method? What are final build and file conventions? |

### Design sources

Sources: Kivbin's Inventory Containers and Combined UML REVISED.pdf, pp. 1-8; Toby's October 15 search design; [DJ confirmation, 22:50 ET](https://discord.com/channels/1546915666207051836/1551781938086412308/1560847543590457395); [Kivbin confirmation, 23:13 ET](https://discord.com/channels/1546915666207051836/1551781938086412308/1560853126339235882); [Inferno proposals, 23:19 ET](https://discord.com/channels/1546915666207051836/1551781938086412308/1560854631045668906). Original files and review history are preserved.

Requirements: [Project 5 GitHub issues](https://github.com/Toby0918/cs410-equipment-lending-system/issues) and FS2026_CS410_Projects.pdf, PDF p. 8, printed p. 7. Milestone scope: [Canvas Architecture and Design assignment](https://umassboston.instructure.com/courses/45539/assignments/409666). This is an architecture/design deliverable before full implementation; open questions are intentionally retained.
