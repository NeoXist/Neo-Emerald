#ifndef GUARD_FOSSIL_POOL_H
#define GUARD_FOSSIL_POOL_H

u16 IsFossilPoolEmpty(void);
u16 TryTakeRandomFossilFromPool(void);
u16 ConfirmFossilPoolTake(void);
void FossilPool_UpdateVisibility(void);

#endif // GUARD_FOSSIL_POOL_H
