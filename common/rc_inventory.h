#ifndef RC_INVENTORY_H
#define RC_INVENTORY_H

// The retail inventory and its save fields hold six logical slots (indices
// 1..6). Keep those arrays and their save fields unchanged for old saves.
#define RC_INVENTORY_LEGACY_SLOTS 6
#define RC_INVENTORY_BAG_SLOTS 3
#define RC_INVENTORY_POCKET_PAGE_SIZE 3

// Storage is reserved for the full capacity from the first build. Raising the
// active page count later therefore does not change any save-field size.
#define RC_INVENTORY_EXTRA_SLOTS 12
#define RC_INVENTORY_CAPACITY ( RC_INVENTORY_LEGACY_SLOTS + RC_INVENTORY_EXTRA_SLOTS )

// Gate B-2: three bag slots plus five pages of three pocket slots = 18 total.
#define RC_INVENTORY_ACTIVE_POCKET_PAGES 5
#define RC_INVENTORY_ACTIVE_SLOTS ( RC_INVENTORY_BAG_SLOTS + RC_INVENTORY_ACTIVE_POCKET_PAGES * RC_INVENTORY_POCKET_PAGE_SIZE )

#endif
