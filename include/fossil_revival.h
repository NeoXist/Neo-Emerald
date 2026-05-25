#ifndef GUARD_FOSSIL_REVIVAL_H
#define GUARD_FOSSIL_REVIVAL_H

u16 FossilRevival_AdvanceReadyIfRegenerating(void);
u16 FossilRevival_GetState(void);
u16 FossilRevival_HasAnyFossilInBag(void);
u16 FossilRevival_CountFossilsInBag(void);
u16 FossilRevival_GetOnlyFossilIndex(void);
u16 FossilRevival_SubmitSelectedFossil(void);
u16 FossilRevival_GetPendingSpecies(void);
u16 FossilRevival_FinishRevival(void);

#endif // GUARD_FOSSIL_REVIVAL_H
