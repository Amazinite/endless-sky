/* ShipInfo.h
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

#pragma once

#include <memory>

class Ship;



// Used to store information about a ship beyond that ship's destruction.
// For example, a projectile can live longer than its ship, but needs to
// be able to have non-owning access to a subset of the ship's information.
class ShipInfo {
public:
	ShipInfo() = default;
	// Intentionally implicit conversions from Ship to ShipInfo.
	ShipInfo(const Ship &ship);
	ShipInfo(const std::shared_ptr<const Ship> &ship);

	// Get a pointer to the ship that backs this info. Note that it may be
	// null if the ship no longer exists.
	const Ship *Origin() const;
	std::shared_ptr<const Ship> OriginPtr() const;

	std::shared_ptr<const Ship> Parent() const;
	bool CanBeCarried() const;
	bool IsYours() const;


private:
	std::weak_ptr<const Ship> ship;

	std::weak_ptr<const Ship> parent;
	bool canBeCarried = false;
	bool isYours = false;
};
