/* ShipInfo.cpp
Copyright (c) 2026 by Amazinite

Endless Sky is free software: you can redistribute it and/or modify it under the
terms of the GNU General Public License as published by the Free Software
Foundation, either version 3 of the License, or (at your option) any later version.

Endless Sky is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A
PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with
this program. If not, see <https://www.gnu.org/licenses/>.
*/

#include "ShipInfo.h"

#include "Ship.h"

using namespace std;



ShipInfo::ShipInfo(const Ship &ship)
	: ship(ship.shared_from_this()), parent(ship.GetParent()), canBeCarried(ship.CanBeCarried()),
	isYours(ship.IsYours())
{
}



ShipInfo::ShipInfo(const shared_ptr<const Ship> &ship)
	: ship(ship), parent(ship->GetParent()), canBeCarried(ship->CanBeCarried()), isYours(ship->IsYours())
{
}



const Ship *ShipInfo::Origin() const
{
	return OriginPtr().get();
}



shared_ptr<const Ship> ShipInfo::OriginPtr() const
{
	return ship.lock();
}



shared_ptr<const Ship> ShipInfo::Parent() const
{
	// If the ship backing this info is still alive, grab its current parent
	// in case it has changed. Otherwise, use the cached parent.
	shared_ptr<const Ship> ship = OriginPtr();
	return ship ? ship->GetParent() : parent.lock();
}



bool ShipInfo::CanBeCarried() const
{
	return canBeCarried;
}



bool ShipInfo::IsYours() const
{
	return isYours;
}
