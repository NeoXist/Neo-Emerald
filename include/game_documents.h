#ifndef GUARD_GAME_DOCUMENTS_H
#define GUARD_GAME_DOCUMENTS_H

typedef void (*MainCallback)(void);

void CB2_InitGameDocuments(MainCallback exitCallback);
void GameDocuments_SyncKeyItem(void);

#endif // GUARD_GAME_DOCUMENTS_H
